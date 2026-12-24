#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <modtopia/modtopia.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif

struct MtMod { int unused; };
struct MtHookCtx { uint64_t r[36]; uint8_t v[32][16]; };
static struct MtMod mod;
static struct MtHookCtx ctx;
static const uint64_t base=0x100000000ULL, gm=0x36e3c50ULL;
static uint8_t guest[0x10000];
static const uint64_t game_state=0x1000, fp=0x5000, screen=0x6000, wrapper=0x2000, row=0x3000;
static int free_build, one_worker, fail_reg, fail_mem;
static double wait_scale=1;
static int logs;
static MtHookFn callbacks[9];
static void *users[9];
static MtConfigFn config_fn;
static const char *names[]={"cost","open_screen","close_screen","construction_wait","requirements","start_trace","state_trace","dispatch_trace","worker_limit"};
static uint64_t module_base(const char *s){return !strcmp(s,"main")?base:0;}
static void logger(MtMod *m,int level,const char *s){(void)m;(void)level;assert(strstr(s,"PKBUILDER"));logs++;}
static int hook(MtMod *m,const char *s,MtHookFn f,void *u){assert(m==&mod);for(unsigned i=0;i<9;i++)if(!strcmp(s,names[i])){callbacks[i]=f;users[i]=u;return MT_OK;}return MT_ERR;}
static uint64_t get_reg(MtHookCtx *c,int r){assert(r>=0&&r<36);return c->r[r];}
static int set_reg(MtHookCtx *c,int r,uint64_t v){if(fail_reg)return MT_ERR;assert(r>=0&&r<36);c->r[r]=v;return MT_OK;}
static int get_vreg(MtHookCtx *c,int r,void *out){assert(r>=0&&r<32);memcpy(out,c->v[r],16);return MT_OK;}
static int set_vreg(MtHookCtx *c,int r,const void *in){assert(r>=0&&r<32);memcpy(c->v[r],in,16);return MT_OK;}
static int read_mem(uint64_t addr,void *out,size_t n){
  if(addr==base+gm&&n==8){memcpy(out,&game_state,8);return MT_OK;}
  if(addr>sizeof guest||n>sizeof guest-addr)return MT_ERR_FAULT;
  memcpy(out,guest+addr,n);return MT_OK;
}
static int write_mem(uint64_t addr,const void *in,size_t n){
  if(addr>sizeof guest||n>sizeof guest-addr)return MT_ERR_FAULT;
  if(fail_mem && addr==screen+0x1228)return MT_ERR_FAULT;
  memcpy(guest+addr,in,n);return MT_OK;
}
static int cfg_bool(MtMod *m,const char *s){assert(m==&mod);return !strcmp(s,"free_build")?free_build:!strcmp(s,"one_worker")?one_worker:0;}
static double cfg_num(MtMod *m,const char *s){assert(m==&mod);assert(!strcmp(s,"wait"));return wait_scale;}
static int cfg_change(MtMod *m,MtConfigFn f,void *u){assert(m==&mod&&u==m);config_fn=f;return MT_OK;}
static void put32(uint64_t a,uint32_t v){memcpy(guest+a,&v,4);}
static uint32_t get32(uint64_t a){uint32_t v;memcpy(&v,guest+a,4);return v;}
static void put64(uint64_t a,uint64_t v){memcpy(guest+a,&v,8);}
static void set_time(float t){memset(ctx.v[8],0,16);memcpy(ctx.v[8],&t,4);}
static float get_time(void){float t;memcpy(&t,ctx.v[8],4);return t;}
static void invoke(unsigned i){assert(callbacks[i]);assert(callbacks[i](&ctx,users[i])==MT_CONTINUE);}
static void reset_workers(void){
  memset(&ctx,0,sizeof ctx);
  ctx.r[29]=fp;ctx.r[MT_REG_SP]=fp-0x200;ctx.r[19]=screen;ctx.r[24]=wrapper;ctx.r[20]=3;
  put64(wrapper+8,row);guest[row+0x24]=0;put32(screen+0x1228,6);
  memset(guest+fp-0x100,0,192);
  guest[fp-0x100]=5;put32(fp-0x100+4,2);
  guest[fp-0x100+8]=6;put32(fp-0x100+12,1);
}
int main(int argc,char **argv){
  assert(argc==2);
#ifdef _WIN32
  HMODULE lib=LoadLibraryA(argv[1]);assert(lib);
  MtModInitFn init=(MtModInitFn)(void*)GetProcAddress(lib,"mod_init");
  const uint32_t *api=(const uint32_t*)(void*)GetProcAddress(lib,"modtopia_api_version");
#else
  void *lib=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL);if(!lib){fprintf(stderr,"%s\n",dlerror());return 1;}
  MtModInitFn init=(MtModInitFn)dlsym(lib,"mod_init");
  const uint32_t *api=dlsym(lib,"modtopia_api_version");
#endif
  assert(init&&api&&*api==0x00000007);
  MtHost host={0};host.size=sizeof host;host.api_version=MT_API_VERSION;
  host.game_version="3.0.0";host.game_build_id="wrong";host.platform="mock";
  host.log=logger;host.hook=hook;host.reg_get=get_reg;host.reg_set=set_reg;
  host.vreg_get=get_vreg;host.vreg_set=set_vreg;host.mem_read=read_mem;host.mem_write=write_mem;
  host.module_base=module_base;host.config_bool=cfg_bool;host.config_number=cfg_num;host.on_config_changed=cfg_change;
  assert(init(&host,&mod)==MT_ERR);
  host.game_build_id="24b7f2793553d9d274609fdd0db4b90f032c50db";
  assert(init(&host,&mod)==MT_OK&&config_fn);
  for(unsigned i=0;i<9;i++)assert(callbacks[i]);
  put32(game_state+0xac,1);guest[game_state+0xb0]=0;
  /* Materials: off, on, online, bad item. */
  ctx.r[28]=10;ctx.r[26]=8;invoke(0);assert(ctx.r[26]==8);
  free_build=1;invoke(0);assert(ctx.r[26]==0);
  guest[game_state+0xb0]=1;ctx.r[26]=8;invoke(0);assert(ctx.r[26]==8);
  guest[game_state+0xb0]=0;ctx.r[28]=0;invoke(0);assert(ctx.r[26]==8);
  /* Timer: independent, range, online. */
  set_time(60);wait_scale=1;invoke(3);assert(get_time()==60);
  wait_scale=0.1;invoke(3);assert(get_time()>5.999f&&get_time()<6.001f);
  set_time(60);wait_scale=0;invoke(3);assert(get_time()==60);
  wait_scale=0.1;guest[game_state+0xb0]=1;invoke(3);assert(get_time()==60);
  guest[game_state+0xb0]=0;
  /* Workers: off, on, rollback, scripted, multiplayer and invalid plan. */
  reset_workers();one_worker=0;invoke(8);assert(get32(screen+0x1228)==6);
  one_worker=1;invoke(8);assert(get32(screen+0x1228)==1&&get32(fp-0x100+4)==1&&get32(fp-0x100+12)==0&&ctx.r[20]==0);
  reset_workers();fail_reg=1;invoke(8);fail_reg=0;assert(get32(screen+0x1228)==6&&get32(fp-0x100+4)==2&&get32(fp-0x100+12)==1&&ctx.r[20]==3);
  reset_workers();fail_mem=1;invoke(8);fail_mem=0;assert(get32(screen+0x1228)==6&&get32(fp-0x100+4)==2&&get32(fp-0x100+12)==1);
  reset_workers();guest[row+0x24]=1;invoke(8);assert(get32(screen+0x1228)==6);
  reset_workers();guest[game_state+0xb0]=1;invoke(8);assert(get32(screen+0x1228)==6);
  guest[game_state+0xb0]=0;
  reset_workers();put32(fp-0x100+4,7);invoke(8);assert(get32(screen+0x1228)==6);
  reset_workers();put32(game_state+0xac,0);invoke(8);assert(get32(screen+0x1228)==6);
  put32(game_state+0xac,1);config_fn(&mod,"one_worker",&mod);assert(logs>0);
  puts("OK: 9 hooks, build ID, materials, timer, workers, rollback, solo guard, config");
  return 0;
}
