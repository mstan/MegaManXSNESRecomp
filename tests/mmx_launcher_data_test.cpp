#include "mmx_launcher_data.h"
#include "host_paths.h"
#include "mod_runtime.h"
#include "recomp_launcher.h"
#include <cassert>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <string>
#include <vector>

namespace fs = std::filesystem;
static fs::path install, beside_appimage;
static std::string checked;
static std::map<std::string, std::string> resources;

/* The shared host's side, without a ROM or a mod catalog. */
extern "C" int snesrecomp_abspath(const char *path, char *out, size_t size) {
  return snprintf(out, size, "%s", fs::absolute(fs::u8path(path)).u8string().c_str()) < (int)size;
}
extern "C" int snesrecomp_install_dir_path(const char *leaf, char *out, size_t size) {
  return snprintf(out, size, "%s", (install / leaf).u8string().c_str()) < (int)size;
}
/* The same folder, except in a running AppImage. */
extern "C" int snesrecomp_exe_dir_path(const char *leaf, char *out, size_t size) {
  if (beside_appimage.empty()) return snesrecomp_install_dir_path(leaf, out, size);
  return snprintf(out, size, "%s", (beside_appimage / leaf).u8string().c_str()) < (int)size;
}
extern "C" SnesRomVerdict snes_rom_identity_check_file(
    const char *path, const SnesRomRevision *, int, const char *, const char *,
    const char *, SnesRomFacts *, char *why, size_t size) {
  checked = path;
  snprintf(why, size, "wrong");
  return fs::path(path).filename() == "good.sfc" ? kSnesRom_Ok : kSnesRom_Wrong;
}
static int set_path(void *, const char *package, const char *, const char *resource, const char *path) {
  resources[std::string(package) + "/" + resource] = path;
  return 1;
}
extern "C" const RecompLauncherCModProvider *snes_mod_runtime_launcher_provider_c(void) {
  static RecompLauncherCModProvider provider = {};
  provider.feature_resource_set_path = set_path;
  return &provider;
}

static std::string read(const fs::path &path) {
  std::ifstream in(path, std::ios::binary);
  return std::string(std::istreambuf_iterator<char>(in), {});
}
static void write(const fs::path &path, const std::string &text) {
  fs::create_directories(path.parent_path());
  std::ofstream(path, std::ios::binary) << text;
}
static void set_data(const std::string &value) {
#ifdef _WIN32
  _putenv_s("RECOMPLAUNCHER_DATA", value.c_str());
#else
  setenv("RECOMPLAUNCHER_DATA", value.c_str(), 1);
#endif
}
static int prepare(std::vector<std::string> in, std::vector<std::string> &out) {
  static const MmxLauncherRom rom = {};
  std::vector<char *> argv;
  for (auto &argument : in) argv.push_back(&argument[0]);
  int argc = (int)argv.size();
  argv.push_back(nullptr);
  char **args = argv.data();
  const int code = MmxLauncherPrepare(&argc, &args, &rom, "[General]\n");
  assert(code || !args[argc]);
  out.assign(args, args + argc);
  return code;
}

int main() {
  const fs::path root = fs::temp_directory_path() / ("mmx-launcher-test-" +
      std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
  fs::create_directories(root / "start");
  const fs::path before = fs::current_path();
  fs::current_path(root / "start");
  install = root / "install";
  const fs::path data = root / "data", packages = data / "mods/preloaded/packages";
  using Args = std::vector<std::string>;
  Args out;
  char path[4096];

  // Without the new arguments and the data folder, nothing changes.
  set_data("");
  const Args plain = {"mmx", "--launcher", "--config", "a.ini", "game.sfc"};
  assert(prepare(plain, out) == 0 && out == plain);
  set_data("relative");
  assert(prepare(plain, out) == 0 && out == plain);
  assert(MmxHostDataPath("cache/x", path, sizeof(path)) && fs::u8path(path) == install / "cache/x");
  assert(fs::directory_iterator(root / "start") == fs::directory_iterator());
  set_data("");

  // --game, both spellings, made absolute and checked.
  const std::string good = (fs::current_path() / "good.sfc").u8string();
  assert(prepare({"mmx", "--game=good.sfc", "--launcher"}, out) == 0);
  assert((out == Args{"mmx", "--launcher", "--rom", good}) && checked == good);
  assert(prepare({"mmx", "--game", "good.sfc"}, out) == 0 && (out == Args{"mmx", "--rom", good}));
  assert(prepare({"mmx", "--game=other.sfc"}, out) == MMX_EXIT_WRONG_ROM);
  // Not ours: left for the host to refuse.
  assert(prepare({"mmx", "--games=1", "--game"}, out) == 0 && (out == Args{"mmx", "--games=1", "--game"}));

  // The launcher's folder: settings, shipped packages and paths.
  write(install / "mods/preloaded/packages/one/1.0/manifest.toml", "one");
  write(install / "mods/preloaded/packages/two/1.0/manifest.toml", "two");
  set_data(data.u8string());
  assert(prepare({"bin/mmx", "--x3-rom=x3.sfc"}, out) == 0);
  assert((out == Args{(data / "mmx").u8string(), "--config", (data / "config.ini").u8string()}));
  assert(fs::equivalent(fs::current_path(), data));
  assert(read(data / "config.ini") == "[General]\n");
  assert(read(packages / "one/1.0/manifest.toml") == "one");
  assert(MmxHostDataPath("cache/x", path, sizeof(path)) && fs::u8path(path) == data / "cache/x");
  assert(!MmxHostDataPath("cache/x", path, 4));
  MmxLauncherApplySourceRoms();
  assert(resources.size() == 1 &&
         resources["megaman-x.weapons.x3/x3-rom"] == (root / "start" / "x3.sfc").u8string());

  // An update: changed and dropped packages follow, the player's files stay.
  write(data / "config.ini", "mine");
  write(data / "mods/preloaded/state.toml", "choices");
  write(packages / "added/1.0/manifest.toml", "added");
  write(install / "mods/preloaded/packages/one/1.0/manifest.toml", "newer");
  fs::remove_all(install / "mods/preloaded/packages/two");
  assert(prepare({"mmx", "--config", "b.ini"}, out) == 0);
  assert((out == Args{(data / "mmx").u8string(), "--config", "b.ini"}));
  assert(read(packages / "one/1.0/manifest.toml") == "newer");
  assert(!fs::exists(packages / "two"));
  assert(read(packages / "added/1.0/manifest.toml") == "added");
  assert(read(data / "mods/preloaded/state.toml") == "choices");
  assert(read(data / "config.ini") == "mine");

  // A running AppImage: the program is in its mount, the packages beside its file.
  install = root / "mount/usr/bin";
  beside_appimage = root / "release";
  write(beside_appimage / "mods/preloaded/packages/three/1.0/manifest.toml", "three");
  set_data((root / "appimage-data").u8string());
  assert(prepare({"mmx"}, out) == 0);
  assert(read(root / "appimage-data/mods/preloaded/packages/three/1.0/manifest.toml") == "three");
  beside_appimage.clear();

#ifdef __linux__
  // The same release unpacked into a plain folder: the program is in usr/bin.
  install = root / "unpacked/usr/bin";
  fs::create_directories(install);
  write(root / "unpacked/mods/preloaded/packages/four/1.0/manifest.toml", "four");
  set_data((root / "unpacked-data").u8string());
  assert(prepare({"mmx"}, out) == 0);
  assert(read(root / "unpacked-data/mods/preloaded/packages/four/1.0/manifest.toml") == "four");
#endif

  // A folder that can't be used is an error of its own.
  write(root / "file", "");
  set_data((root / "file").u8string());
  assert(prepare({"mmx"}, out) == MMX_EXIT_NO_DATA_FOLDER);

  fs::current_path(before);
  fs::remove_all(root);
}
