#include "mmx_armor.h"
#include "mmx_zero.h"
#include "mod_runtime.h"
#include "snes/interp_bridge.h"
#include "desktop/host_api.h"
#include <stdio.h>

extern uint8_t g_ram[0x20000];
enum {
  PRESERVE_SUB_TANK = 1,
  EXIT_UNBEATEN_STAGE = 2,
  HELD_DASH_WALL_JUMP = 4,
  HELD_DASH_GROUND_JUMP = 8,
  NO_DOUBLE_TAP_DASH = 16
};
static unsigned features;

/* The reference callbacks and the compiled instruction owners share this
 * decision. A redirect always resumes an existing native continuation. */
uint32_t MmxGameplayQolApplyOpcode(CpuState *cpu,uint32_t pc) {
  uint32_t bank=pc&0xff0000;
  pc&=0x7fffff;
  if(!features)return 0;
  if(pc==0x00c723 && (features&PRESERVE_SUB_TANK) && g_ram[0x1f9a] &&
      (g_ram[0xbcf]&127)>=g_ram[0x1f9a])
    return bank|0xc767; /* Native menu cleanup, before another tank decrement. */
  if(pc==0x00c93f && (features&EXIT_UNBEATEN_STAGE)) {
    unsigned stage=g_ram[0x1f7a];
    if(!stage || stage>=13)return 0;
    /* The Boss Rush veto runs at the earlier C93C entry. Only report an
     * available Escape Unit; confirmation, fade and progress remain native. */
    cpu->A=(cpu->A&0xff00)|64;
    cpu->X=(uint16_t)(stage*2);
    cpu->_flag_Z=cpu->_flag_N=cpu->_flag_C=0;
    cpu->P&=(uint8_t)~0x83;
    return bank|0xc94e;
  }
  /* Use the same dash permission as the native player, including Zero's
   * innate dash, without granting the shared inventory a leg upgrade. */
  if(cpu->D!=0xba8 || !(MmxZeroUpgradeBits(0x019793,g_ram[0x1f99])&8) ||
      g_ram[0x1f23] || !(g_ram[0xbde]&128))return 0;
  if(pc==0x018777 && (features&HELD_DASH_WALL_JUMP) && !g_ram[0xc14]) {
    /* Preserve the native wall-boost lockout and its dash-jump flag. The
     * continuation chooses the wall side and signs the horizontal velocity. */
    g_ram[0xbfd]=16;
    cpu->X=16;
    cpu->A=0x0375;
    cpu->_flag_Z=cpu->_flag_N=0;cpu->P&=(uint8_t)~0x82;
    return bank|0x8789;
  }
  if(pc==0x0195f2 && (features&HELD_DASH_GROUND_JUMP)) {
    /* Jump was already accepted and its native jump flag initialized. Use
     * the ordinary boosted-jump branch instead of synthesizing a Dash edge. */
    g_ram[0xbfd]=16;
    MmxArmorMarkDashJump();
    return bank|0x9650;
  }
  return 0;
}
static void hook(CpuState *cpu,uint32_t pc) {
  /* The compiled owner applies this through apply_zero_hooks.py. */
  if((pc&0x7fffff)==0x01971f) {
    unsigned value=MmxZeroUpgradeBits(0x01971c,cpu->A&255);
    cpu->A=(uint16_t)((cpu->A&0xff00)|value);
    cpu->_flag_Z=!value;cpu->_flag_N=(value&128)!=0;
    cpu->P=(uint8_t)((cpu->P&~0x82)|(cpu->_flag_Z?2:0)|(cpu->_flag_N?128:0));
    return;
  }
  uint32_t redirect=MmxGameplayQolApplyOpcode(cpu,pc);
  if(redirect)interp_bridge_pre_opcode_redirect(redirect);
}
static void enable(unsigned feature) {
  bool registered=features!=0;
  features|=feature;
  if(registered)return;
  static const uint32_t sites[]={0x80c723,0x80c93f,0x818777,0x8195f2,0x81971f};
  bool ok=true;
  for(unsigned i=0;i<sizeof(sites)/sizeof(*sites);++i)
    ok=interp_bridge_add_pre_opcode_hook(sites[i],hook) && ok;
  if(!ok) {
    fprintf(stderr,"[mmx-gameplay-qol] Cannot enable the selected gameplay option\n");
    snesrecomp_request_exit();
  }
}
static void preserve_sub_tank(void) {enable(PRESERVE_SUB_TANK);}
static void exit_unbeaten_stage(void) {enable(EXIT_UNBEATEN_STAGE);}
static void held_dash_wall_jump(void) {enable(HELD_DASH_WALL_JUMP);}
static void held_dash_ground_jump(void) {enable(HELD_DASH_GROUND_JUMP);}
static void no_double_tap_dash(void) {
  enable(NO_DOUBLE_TAP_DASH);
  MmxZeroSetDoubleTapDash(false);
}
static void reset(void) {features=0;MmxZeroSetDoubleTapDash(true);}
SNES_MOD_CONSTRUCTOR(mmx_register_gameplay_qol_plugins) {
  snes_mod_register_reset_callback(reset);
  snes_mod_register_activation_plugin("megaman-x.qol.sub-tank",preserve_sub_tank);
  snes_mod_register_activation_plugin("megaman-x.qol.escape",exit_unbeaten_stage);
  snes_mod_register_activation_plugin("megaman-x.qol.wall-jump",held_dash_wall_jump);
  snes_mod_register_activation_plugin("megaman-x.qol.ground-jump",held_dash_ground_jump);
  snes_mod_register_activation_plugin("megaman-x.qol.no-double-tap-dash",no_double_tap_dash);
}
