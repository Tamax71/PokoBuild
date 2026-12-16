#ifndef WORKER_PLAN_H
#define WORKER_PLAN_H
#include <stdint.h>
static uint32_t count_at(const uint8_t *p){return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
static int plan_one_worker(const uint8_t old[192],uint8_t next[192],uint32_t total,int32_t generic,int32_t *new_generic,unsigned *groups){
 static const unsigned offsets[]={4,12,20,0x94,0x9c,0xa4,0xac,0xb4,0xbc};
 unsigned sum=0, n=0, selected=0;
 *groups=0;
 if(total<=1 || total>64 || generic>64 || generic< -64) return 0;
 for(unsigned i=0;i<sizeof offsets/sizeof offsets[0];i++){
  unsigned k=offsets[i]; uint32_t v=count_at(old+k);
  if(v>64)return 0;
  if(v){if(!old[k-4] || old[k-4]>63)return 0;sum+=v;n++;if(!selected)selected=k;}
 }
 *groups=n;
 if(sum+(generic>0?(unsigned)generic:0)!=total)return 0;
 for(unsigned i=0;i<192;i++)next[i]=old[i];
 if(n){for(unsigned i=0;i<sizeof offsets/sizeof offsets[0];i++){unsigned k=offsets[i]; if(count_at(old+k)){for(unsigned j=0;j<4;j++)next[k+j]=0;}} next[selected]=1;*new_generic=0;}
 else {*new_generic=1;}
 return 1;
}
#endif
