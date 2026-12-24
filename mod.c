#include <modtopia/modtopia.h>
MT_DECLARE_MOD()
static const MtHost *H;
static uint64_t gm,base;
static int offline(void){uint64_t p=0;uint32_t perm=0;uint8_t online=1;return H->mem_read(gm,&p,8)==MT_OK && p && H->mem_read(p+0xac,&perm,4)==MT_OK && perm && H->mem_read(p+0xb0,&online,1)==MT_OK && !(online&1);}
static int setup(const MtHost *h){const char *id="24b7f2793553d9d274609fdd0db4b90f";if(!h||!h->game_build_id)return 0;for(int i=0;i<32;i++)if(h->game_build_id[i]!=id[i])return 0;H=h;base=h->module_base("main");if(!base)return 0;gm=base+0x36e3c50;return 1;}
static void hex8(char *p,uint32_t v){const char *d="0123456789abcdef";for(int i=7;i>=0;i--){p[i]=d[v&15];v>>=4;}}
static void emit(MtMod *m,const char *tag,uint32_t a,uint32_t b,uint32_t d){char s[128];unsigned n=0;while(tag[n]){s[n]=tag[n];n++;}s[n++]=' ';hex8(s+n,a);n+=8;s[n++]=' ';hex8(s+n,b);n+=8;s[n++]=' ';hex8(s+n,d);n+=8;s[n]=0;H->log(m,MT_LOG_INFO,s);}
static unsigned logged, opened, closed;
static int enabled(MtMod *m){return H->config_bool(m,"free_build") == 1;}
static void changed(MtMod *m,const char *key,void *u){(void)key;(void)u;union {float f;uint32_t i;} v={(float)H->config_number(m,"wait")};emit(m,"PKBUILDER settings free/one/waitbits",enabled(m),H->config_bool(m,"one_worker")==1,v.i);}
static int cost(MtHookCtx *c,void *u){MtMod *m=u;if(!offline())return MT_CONTINUE;
 uint32_t id=(uint32_t)H->reg_get(c,28), qty=(uint32_t)H->reg_get(c,26);
 if(id==0 || id>=6000 || !qty || qty>65535)return MT_CONTINUE;
 int active=enabled(m); int ok=active && H->reg_set(c,26,0)==MT_OK;
 if(__atomic_fetch_add(&logged,1,__ATOMIC_RELAXED)<80)emit(m,ok?"PKBUILDER free item/qty/result":"PKBUILDER normal item/qty/result",id,qty,ok?0:qty);
 return MT_CONTINUE;}
static int open_screen(MtHookCtx *c,void *u){if(offline() && __atomic_fetch_add(&opened,1,__ATOMIC_RELAXED)<30)emit(u,"PKBUILDER screen open type/stage/record",(uint32_t)H->reg_get(c,0),(uint32_t)H->reg_get(c,1),(uint32_t)H->reg_get(c,2));return MT_CONTINUE;}
static int close_screen(MtHookCtx *c,void *u){if(offline() && __atomic_fetch_add(&closed,1,__ATOMIC_RELAXED)<30)emit(u,"PKBUILDER kit close caller",(uint32_t)(H->reg_get(c,30)-base),0,0);return MT_CONTINUE;}
int _fltused=0;
static unsigned waits,wait_calls;
static int construction_wait(MtHookCtx *c,void *u){
 MtMod *m=u;
 int solo=offline();
 float f=(float)H->config_number(m,"wait");
 float old=mt_vreg_f32(H,c,8);
 union {float f;uint32_t i;} raw={old},cfg={f};
 if(__atomic_fetch_add(&wait_calls,1,__ATOMIC_RELAXED)<24)emit(m,"PKBUILDER wait probe solo/old/factor",solo,raw.i,cfg.i);
 if(!solo || !(f>=0.0999f && f<1.0f))return MT_CONTINUE;
 if(f<0.1f)f=0.1f;
 if(!(old>0.0f && old<=3.402823466e38f))return MT_CONTINUE;
 float val=old*(float)f;
 if(mt_vreg_set_f32(H,c,8,val)==MT_OK && __atomic_fetch_add(&waits,1,__ATOMIC_RELAXED)<40){
 union {float f;uint32_t i;} a={old},b={val},d={(float)f};
 emit(m,"PKBUILDER wait old/new/factor (float bits)",a.i,b.i,d.i);
 }
 return MT_CONTINUE;
}
static unsigned trace_req,trace_start,trace_state,trace_dispatch;
static uint32_t rd8(uint64_t p){uint8_t v=255;H->mem_read(p,&v,1);return v;}
static int requirements(MtHookCtx*c,void*u){if(!offline()||__atomic_fetch_add(&trace_req,1,__ATOMIC_RELAXED)>=100)return MT_CONTINUE;uint64_t p=H->reg_get(c,21);emit(u,"PKBUILDER req result/state/slot",(uint32_t)H->reg_get(c,0),rd8(p+0x55),rd8(p+0x5d));return MT_CONTINUE;}
static int start_trace(MtHookCtx*c,void*u){if(!offline()||__atomic_fetch_add(&trace_start,1,__ATOMIC_RELAXED)>=60)return MT_CONTINUE;uint64_t p=H->reg_get(c,0);emit(u,"PKBUILDER start state/slot/arg",rd8(p+0x55),rd8(p+0x5d),(uint32_t)H->reg_get(c,1));return MT_CONTINUE;}
static int state_trace(MtHookCtx*c,void*u){if(!offline()||__atomic_fetch_add(&trace_state,1,__ATOMIC_RELAXED)>=180)return MT_CONTINUE;uint64_t p=H->reg_get(c,0);emit(u,"PKBUILDER state old/new/slot",rd8(p+0x55),(uint32_t)H->reg_get(c,1),rd8(p+0x5d));return MT_CONTINUE;}
static int dispatch_trace(MtHookCtx*c,void*u){if(!offline()||__atomic_fetch_add(&trace_dispatch,1,__ATOMIC_RELAXED)>=180)return MT_CONTINUE;uint64_t p=H->reg_get(c,19);emit(u,"PKBUILDER dispatch state/kind/building",rd8(p+0x55),(uint32_t)H->reg_get(c,2),(uint32_t)H->reg_get(c,4));emit(u,"PKBUILDER dispatch slot/arg5/arg6",rd8(p+0x5d),(uint32_t)H->reg_get(c,5),(uint32_t)H->reg_get(c,6));return MT_CONTINUE;}
/* Shared native worker-list builder. Its local count descriptors are consumed
 * by the game's own candidate-selection loops. Never edit saved worker IDs. */
#include "worker_plan.h"
static unsigned worker_logs;
static int worker_limit(MtHookCtx *c, void *u){
 MtMod *m=u;
 if(!offline() || H->config_bool(m,"one_worker")!=1) return MT_CONTINUE;
 uint64_t fp=H->reg_get(c,29), sp=H->reg_get(c,MT_REG_SP), screen=H->reg_get(c,19);
 uint64_t wrapper=H->reg_get(c,24), row=0;
 uint32_t total=0; int32_t generic=(int32_t)H->reg_get(c,20);
 uint8_t flag=0, old[192], next[192];
 if(!fp || fp<sp || fp-sp<0x100 || fp-sp>0x2000 || !screen || !wrapper ||
 H->mem_read(wrapper+8,&row,8)!=MT_OK || !row ||
 H->mem_read(row+0x24,&flag,1)!=MT_OK ||
 H->mem_read(screen+0x1228,&total,4)!=MT_OK) return MT_CONTINUE;
 if(total<=1) return MT_CONTINUE;
 if(flag&1){if(__atomic_fetch_add(&worker_logs,1,__ATOMIC_RELAXED)<80)emit(m,"PKBUILDER worker skip scripted",total,flag,(uint32_t)H->reg_get(c,22));return MT_CONTINUE;}
 if(H->mem_read(fp-0x100,old,sizeof old)!=MT_OK) return MT_CONTINUE;
 int32_t new_generic=0; unsigned groups=0;
 int result=plan_one_worker(old,next,total,generic,&new_generic,&groups);
 if(result!=1){if(__atomic_fetch_add(&worker_logs,1,__ATOMIC_RELAXED)<80)emit(m,"PKBUILDER worker skip total/generic/groups",total,(uint32_t)generic,groups);return MT_CONTINUE;}
 uint32_t one=1;
 if(H->mem_write(fp-0x100,next,sizeof next)!=MT_OK)return MT_CONTINUE;
 if(H->mem_write(screen+0x1228,&one,4)!=MT_OK){H->mem_write(fp-0x100,old,sizeof old);return MT_CONTINUE;}
 if(H->reg_set(c,20,(uint32_t)new_generic)!=MT_OK){H->mem_write(screen+0x1228,&total,4);H->mem_write(fp-0x100,old,sizeof old);return MT_CONTINUE;}
 if(__atomic_fetch_add(&worker_logs,1,__ATOMIC_RELAXED)<80)emit(m,"PKBUILDER workers old/new/specialty_groups",total,one,groups);
 return MT_CONTINUE;
}
MT_EXPORT int mod_init(const MtHost *h,MtMod *m){if(!setup(h)||!h->vreg_get||!h->vreg_set||!h->mem_write)return MT_ERR;
if(h->hook(m,"cost",cost,m)!=MT_OK || h->hook(m,"open_screen",open_screen,m)!=MT_OK || h->hook(m,"close_screen",close_screen,m)!=MT_OK)return MT_ERR;
if(h->hook(m,"construction_wait",construction_wait,m)!=MT_OK)return MT_ERR;
if(h->hook(m,"requirements",requirements,m)!=MT_OK||h->hook(m,"start_trace",start_trace,m)!=MT_OK||h->hook(m,"state_trace",state_trace,m)!=MT_OK||h->hook(m,"dispatch_trace",dispatch_trace,m)!=MT_OK)return MT_ERR;
if(h->hook(m,"worker_limit",worker_limit,m)!=MT_OK)return MT_ERR;
if(h->on_config_changed(m,changed,m)!=MT_OK)return MT_ERR;
changed(m,0,0);h->log(m,MT_LOG_INFO,"PKBUILDER 1.2.1 experimental multi-specialty limit");return MT_OK;}
