#include "mmx_armor.h"
#include "mmx_zero.h"
#include "mmx_weapons.h"
#include "mod_runtime.h"
#include "snes/interp_bridge.h"
#include "desktop/host_api.h"
#include <stdio.h>

extern uint8_t g_ram[0x20000];
static bool auto_charge_enabled,rapid_fire_enabled;

/* Work with the game's mapped Shot action, after pad recording and co-op seat
 * projection. The native weapon still owns cooldown, energy and shot limits. */
static void fire_intent(bool ready,bool *held,bool *pressed) {
  bool physical_held=*held,physical_pressed=*pressed;
  if(auto_charge_enabled)*held=!physical_held;
  if(rapid_fire_enabled && physical_held) {
    *held=false;*pressed=true;
  }
  /* Native release chooses the charge tier. Do not also request a pellet on
   * the same button press as an automatically charged release. */
  if(auto_charge_enabled && physical_pressed && ready)*pressed=false;
}

static bool player_fire_input(const uint8_t *ram) {
  /* The title cursor also runs the player shot routine. Never synthesize a
   * charge there, or its looping sound carries over into Option Mode. */
  return ram[0xd1]==2 && ram[0xd2]==4 && ram[0xd3]==4 &&
      ram[0xba9]==2 && !MmxZeroActive();
}

/* $81:9FE1 already repeats Fire Wave (weapon offset 8) before dispatch, from
 * its own read of held Shot. Its shots stay native; only its charge is ours. */
static bool repeats_natively(const uint8_t *ram) {return ram[0xbdb]==8;}

static void armor_fire_intent(const uint8_t *ram,bool ready,bool *held,bool *pressed) {
  if(player_fire_input(ram) && !repeats_natively(ram))fire_intent(ready,held,pressed);
}

unsigned MmxFireControlsShotRead(CpuState *cpu,unsigned original,bool held_read) {
  if((!auto_charge_enabled && !rapid_fire_enabled) || cpu->D!=0xba8 ||
      !player_fire_input(g_ram) || MmxWeaponsGetState().weapon || MmxArmorOwnsFireInput())return original;
  if(!held_read && repeats_natively(g_ram))return original;
  bool held=(g_ram[0xbdf]&64)!=0,pressed=(g_ram[0xbe3]&64)!=0;
  bool ready=!g_ram[0xbdb] &&
      (MmxArmorEnabled()?MmxArmorBusterReady():g_ram[0xc00]==4);
  /* Auto Charge is for the buster. Rapid Fire can repeat native X1 special
   * weapons too, but never turns their charge path into a held charge. */
  if(!held_read || !g_ram[0xbdb])fire_intent(ready,&held,&pressed);
  else if(rapid_fire_enabled)held=false;
  return (original&~64u)|((held_read?held:pressed)?64u:0u);
}

static void shot_read(CpuState *cpu,uint32_t pc) {
  pc&=0x7fffff;
  bool held_read=pc==0x01984c || pc==0x01985b || pc==0x01988c;
  unsigned value=MmxFireControlsShotRead(cpu,cpu->A&255,held_read);
  cpu->A=(cpu->A&0xff00)|value;
  cpu->_flag_Z=!value;cpu->_flag_N=(value&128)!=0;
  cpu->P=(cpu->P&~0x82)|(cpu->_flag_Z?2:0)|(cpu->_flag_N?128:0);
}

static bool register_hooks(void) {
  /* Reference execution reaches these post-LDA instruction boundaries.
   * Compiled blocks read the same helper at the LDA itself: these PCs may
   * otherwise lie inside a block with no mutable-hook boundary. */
  static const uint32_t sites[]={
    0x01984c,0x01985b,0x01988c,
    0x018332,0x0183c0,0x018430,0x0184b8,0x018562,0x01862f,
    0x018759,0x0187a0,0x01887a,0x018956,0x0189d1,0x018e14};
  bool ok=true;
  for(unsigned i=0;i<sizeof(sites)/sizeof(*sites);++i)
    ok=interp_bridge_add_pre_opcode_hook(sites[i],shot_read) && ok;
  MmxArmorSetFireQuery(armor_fire_intent);
  return ok;
}

static void enable(bool charge) {
  if(charge)auto_charge_enabled=true;
  else rapid_fire_enabled=true;
  if(!register_hooks()) {
    fprintf(stderr,"[mmx-fire-controls] Cannot enable the selected firing control\n");
    snesrecomp_request_exit();
  }
}
static void auto_charge(void) {enable(true);}
static void rapid_fire(void) {enable(false);}
static void reset(void) {auto_charge_enabled=rapid_fire_enabled=false;}
SNES_MOD_CONSTRUCTOR(mmx_register_fire_controls_plugins) {
  snes_mod_register_reset_callback(reset);
  snes_mod_register_activation_plugin("megaman-x.qol.auto-charge",auto_charge);
  snes_mod_register_activation_plugin("megaman-x.qol.rapid-fire",rapid_fire);
}
