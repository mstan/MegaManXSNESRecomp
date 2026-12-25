/* Leaving a stage with a weapon selected (#219). The original clears the whole
 * player block at $00:DB3F on a stage clear, exit, death and game over, so X
 * starts again with the buster. An imported X2/X3 selection must end at the
 * same moment, in play, on the weapon bar and in the body colors. The native
 * weapon on page 0 is the control for every route. */
enum { LEAVE_CLEAR, LEAVE_EXIT, LEAVE_DEATH, LEAVE_GAME_OVER, LEAVE_ROUTES };
static const char *const kLeaveRoutes[]={"clear","exit","death","game-over"};
static bool leave_playing(void) {
  return g_ram[0xd1]==2 && g_ram[0xd2]==4 && g_ram[0xd3]==4 && g_ram[0xba9]==2 &&
      !g_ram[0xbaa] && (g_ram[0xbcf]&127) && (g_ram[0xbd3]&4) && !g_ram[0x1f0c];
}
static bool leave_unarmed(void) {
  MmxWeaponsState w=MmxWeaponsGetState();MmxCoopState s=MmxCoopGetState();
  if(g_ram[0xbdb] || w.page || w.weapon || w.menu_page || w.charge || w.cooldown) return false;
  if(MmxCoopEnabled()) for(unsigned seat=0;seat<2;++seat)
    if(s.players[seat].body[0x33] || s.players[seat].weapons.page || s.players[seat].weapons.weapon) return false;
  return true;
}
static void leave_picture(uint32_t *pixels,const char *route,unsigned page,const char *moment) {
  char suffix[64];snprintf(suffix,sizeof(suffix),"leave-%s-%u-%s",route,page,moment);
  check(MmxRendererDraw(pixels,(MmxRenderView){256,0,4.0/3.0},true),"weapon display renders");
  hitbox_bmp(pixels,256,suffix);
}
static void leave_select(unsigned page) {
  /* Own two X1 weapons, then use the ordinary shoulder change. */
  for(unsigned i=0;i<2;++i) g_ram[0x1f88+i*2]=0xdc;
  MmxWeaponsState w=MmxWeaponsGetState();w.page=(uint8_t)page;w.weapon=0;MmxWeaponsSetState(w);
  for(unsigned n=0;n<2;++n) {frame(SNES_PAD_R);frame(0);}
  for(unsigned i=0;i<20;++i) frame(0);
  w=MmxWeaponsGetState();
  check(page ? w.page==page && w.weapon==2 && !g_ram[0xbdb] : g_ram[0xbdb]==4 && !w.page,
      "a weapon is selected before leaving");
}
static void leave_stage(unsigned route) {
  if(route==LEAVE_CLEAR) g_ram[0x1f23]=0x80; /* the boss script's victory flag */
  else if(route==LEAVE_EXIT) {
    frame(SNES_PAD_START);zero_replay(120);
    check(g_ram[0x1f10]>=6,"pause menu opens");
    g_ram[0x1ed2]=9;frame(SNES_PAD_START); /* the cursor on EXIT */
  } else {
    g_ram[0x1f80]=route==LEAVE_DEATH ? 2 : 0;
    for(unsigned seat=0;seat<(MmxCoopEnabled()?2u:1u);++seat) {
      if(MmxCoopEnabled()) MmxCoopSelect(g_ram,seat);
      g_ram[0xbcf]=128;g_ram[0xbaa]=12;g_ram[0xbab]=0;
    }
    if(MmxCoopEnabled()) MmxCoopSelect(g_ram,0);
  }
  bool left=false;
  for(unsigned i=0;i<900 && !left;++i) {frame(0);left=g_ram[0xd2]!=4 || g_ram[0xd3]!=4;}
  check(left,"the original leaves the stage");
}
/* Press through the demonstration and stage select, never in a stage: opening
 * the pause menu there would redraw a missing weapon bar. */
static unsigned leave_arrive(bool expect) {
  bool cleared=false,kept=false;unsigned n;
  for(n=0;n<9000 && !leave_playing();++n) {
    bool loading=g_ram[0xd2]==4 && g_ram[0xd3]<4;
    frame(g_ram[0xd2]==4 && g_ram[0xd3]<=4 ? 0 : n%60==30 ? SNES_PAD_START :
        n%60==45 && !g_ram[0xd2] ? SNES_PAD_A|SNES_PAD_B : 0);
    if(loading && g_ram[0xd3]==2) {cleared=true;kept|=!leave_unarmed();}
  }
  check(n<9000,"play resumes in a stage");
  if(expect) check(cleared && !kept,"no weapon survives into the next stage's loading");
  zero_replay(90);
  return n;
}
static void weapon_leave_checks(const char *assets,const char *zero,uint8_t *start,size_t cap) {
  check(MmxWeaponsLoad(assets),"load weapons for leaving a stage");
  MmxZeroRegisterHooks();hitbox_boot();
  g_ram[0x1f9b]=1; /* opening stage finished: the next clear reaches stage select */
  g_ram[0x1f7a]=8;leave_stage(LEAVE_CLEAR);leave_arrive(false);
  unsigned stage=g_ram[0x1f7a];check(stage>0 && stage<9,"a Maverick stage starts from stage select");
  g_ram[0x1f86+stage*2]|=0x40; /* a beaten stage offers EXIT */
  size_t n=RtlSaveSnapshotToMemory(start,cap);
  static uint32_t selected[256*224],control[2][256*224],picture[256*224];
  unsigned control_frames=0,control_energy=0;
  for(unsigned route=0;route<LEAVE_ROUTES;++route) for(unsigned page=0;page<=2;++page) {
    const char *name=kLeaveRoutes[route];
    check(RtlLoadSnapshotFromMemory(start,n),"restore the stage");
    leave_select(page);leave_picture(selected,name,page,"before");
    MmxWeaponsState w=MmxWeaponsGetState();unsigned item=page ? (page-1)*8+1 : 0;
    if(page) {w.energy[item]=9;MmxWeaponsSetState(w);} else g_ram[0x1f8a]=0xc9;
    leave_stage(route);unsigned waited=leave_arrive(true);
    check(leave_unarmed() && !MmxWeaponsCombatActive(),"the next stage starts with the buster");
    unsigned energy=page ? MmxWeaponsGetState().energy[item] : g_ram[0x1f8a]&63u;
    leave_picture(page ? picture : control[0],name,page,"after");
    if(page) check(!memcmp(picture,control[0],sizeof(picture)),"weapon bar and body colors match the original's");
    check(memcmp(selected,page ? picture : control[0],sizeof(selected)),"the selected weapon was on display before");
    frame(SNES_PAD_Y);zero_replay(6);
    check(!MmxWeaponsCombatActive(),"the first shot is not an imported weapon");
    leave_picture(page ? picture : control[1],name,page,"shot");
    if(page) check(!memcmp(picture,control[1],sizeof(picture)) && waited==control_frames && energy==control_energy,
        "first shot, timing and energy match the original's");
    else {control_frames=waited;control_energy=energy;}
    printf("%s, page %u: buster after %u frames, energy %u\n",name,page,waited,energy);
  }
  /* The scripted walk ($08:D6CE) and the arm-upgrade capsule ($07:CCF2) store
   * the buster themselves. */
  for(unsigned scene=0;scene<2;++scene) for(unsigned page=1;page<=2;++page) {
    check(RtlLoadSnapshotFromMemory(start,n),"restore the stage");leave_select(page);
    /* Their bodies wait on sound and graphics transfers; run the boundary that
     * opens the straight line to the store. */
    extern bool MmxNativeGuestHook(CpuState *,uint32_t,unsigned,bool,uint32_t *);
    uint32_t pc=scene ? 0x87ccc9 : 0x88d6c1,target;CpuState native=g_cpu;
    unsigned mx=(native.m_flag&1u)<<1|(native.x_flag&1u);
    check(interp_bridge_native_hooks_armed(pc) && !MmxNativeGuestHook(&native,pc,mx,false,&target),
        "scene boundary is hooked and continues");
    MmxWeaponsState w=MmxWeaponsGetState();
    check(!w.weapon && w.page==page && !g_ram[0xbdb] && g_ram[0x1f12]==4 && g_ram[0xc0f]==3,
        "a scene that takes the weapon takes the imported one, and keeps its set");
  }
  /* The last pass is a fallen player's return beside the partner. */
  if(zero) for(unsigned route=0;route<=LEAVE_ROUTES;++route) {
    MmxCoopDisable();check(RtlLoadSnapshotFromMemory(start,n),"restore the stage for two players");
    if(!route) {check(MmxZeroLoad(zero),"co-op assets load");MmxCoopRegisterHooks();}
    check(MmxCoopEnable(MMX_COOP_X),"two players join");
    for(unsigned i=0;i<900 && (!MmxCoopGetState().initialized || MmxCoopGetState().stage_pending ||
        MmxCoopTransitionActive() || MmxCoopGetState().players[1].status!=MMX_COOP_ALIVE);++i) frame(0);
    for(unsigned seat=0;seat<2;++seat) {
      check(MmxCoopSelect(g_ram,seat),"seat selects");
      MmxWeaponsState w=MmxWeaponsGetState();w.page=w.menu_page=(uint8_t)(seat+1);w.weapon=2;MmxWeaponsSetState(w);
      MmxCoopCapture(g_ram);
    }
    MmxCoopSelect(g_ram,0);
    if(route==LEAVE_ROUTES) {
      MmxCoopState fallen=MmxCoopGetState();MmxCoopPlayer *p=&fallen.players[1];
      p->status=MMX_COOP_FALLEN;p->body[0x27]=0;p->weapons.energy[9]=7;MmxCoopSetState(&fallen);
      g_ram[0x1f80]=2;zero_replay(4);coop_frames(1,0,SNES_PAD_SELECT);
      for(unsigned i=0;i<300 && (MmxCoopTransitionActive() ||
          MmxCoopGetState().players[1].status!=MMX_COOP_ALIVE);++i) frame(0);
      fallen=MmxCoopGetState();
      check(p->status==MMX_COOP_ALIVE && g_ram[0x1f80]==1,"a spare life brings the fallen player back");
      check(!p->body[0x33] && !p->weapons.page && !p->weapons.weapon && !p->weapons.menu_page &&
          p->weapons.energy[9]==7,"he returns with the buster and his own energy");
      check(fallen.players[0].weapons.page==1 && fallen.players[0].weapons.weapon==2,"his partner keeps a weapon");
      puts("return, two players: buster");continue;
    }
    leave_stage(route);leave_arrive(true);
    check(leave_unarmed(),"both players start the next stage with the buster");
    printf("%s, two players: buster\n",kLeaveRoutes[route]);
  }
  puts("MMX WEAPON STAGE LEAVE CHECKS PASSED");
}
