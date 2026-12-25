/* Rapid Fire and Auto Charge at the mapped Shot reads, per X1 weapon. */
#include "mmx_armor.h"
#include "mmx_weapons.h"
#include "mmx_zero.h"
#include "mod_runtime.h"
#include "snes/interp_bridge.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

uint8_t g_ram[0x20000];
unsigned MmxFireControlsShotRead(CpuState *cpu,unsigned original,bool held_read);
static void (*rapid)(void),(*charge)(void),(*reset)(void);
static bool zero;

bool MmxZeroActive(void) {return zero;}
bool MmxArmorOwnsFireInput(void) {return false;}
bool MmxArmorEnabled(void) {return false;}
bool MmxArmorBusterReady(void) {return false;}
void MmxArmorSetFireQuery(void (*query)(const uint8_t *,bool,bool *,bool *)) {(void)query;}
MmxWeaponsState MmxWeaponsGetState(void) {MmxWeaponsState s;memset(&s,0,sizeof(s));return s;}
bool interp_bridge_add_pre_opcode_hook(uint32_t pc,InterpPreOpcodeHook hook) {(void)pc;(void)hook;return true;}
void snesrecomp_request_exit(void) {abort();}
int snes_mod_register_reset_callback(SNESModActivationCallback callback) {reset=callback;return 1;}
int snes_mod_register_activation_plugin(const char *id,SNESModActivationCallback callback) {
  if(strstr(id,"rapid"))rapid=callback;else charge=callback;
  return 1;
}

static unsigned read_shot(unsigned weapon,bool held,bool pressed,bool held_read) {
  static CpuState cpu;
  cpu.D=0xba8;
  g_ram[0xd1]=2;g_ram[0xd2]=g_ram[0xd3]=4;g_ram[0xba9]=2;
  g_ram[0xbdb]=(uint8_t)weapon;g_ram[0xbdf]=held?64:0;g_ram[0xbe3]=pressed?64:0;
  return MmxFireControlsShotRead(&cpu,(held_read?held:pressed)?64:0,held_read);
}

int main(void) {
  enum {FIRE_WAVE=8};
  reset();
  for(unsigned w=0;w<=16;w+=2) {
    assert(read_shot(w,true,false,true)==64); /* both controls off: native */
    assert(read_shot(w,true,false,false)==0);
  }
  rapid();
  for(unsigned w=0;w<=16;w+=2) {
    assert(read_shot(w,true,false,true)==0);  /* held Shot charges nothing */
    /* Fire Wave repeats by itself: only a native press reaches its shot. */
    assert(read_shot(w,true,false,false)==(w==FIRE_WAVE?0u:64u));
    assert(read_shot(w,true,true,false)==64);
    assert(read_shot(w,false,false,false)==0);
  }
  g_ram[0xbdb]=0;zero=true;assert(read_shot(FIRE_WAVE,true,false,true)==64);zero=false;
  reset();charge();
  assert(read_shot(0,false,false,true)==64 && read_shot(0,true,false,true)==0);
  for(unsigned w=2;w<=16;w+=2)assert(read_shot(w,true,false,true)==64); /* weapons charge natively */
  return 0;
}
