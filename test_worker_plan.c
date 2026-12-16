#include <assert.h>
#include "worker_plan.h"
int main(void){uint8_t a[192]={0},b[192];int32_t g;unsigned n;
 assert(plan_one_worker(a,b,6,6,&g,&n)==1&&g==1&&n==0);
 a[0]=5;a[4]=1;assert(plan_one_worker(a,b,6,5,&g,&n)==1&&g==0&&n==1&&b[4]==1);
 a[4]=6;assert(plan_one_worker(a,b,6,0,&g,&n)==1&&g==0&&b[4]==1);
 a[8]=6;a[12]=1;assert(plan_one_worker(a,b,7,0,&g,&n)==1&&n==2&&g==0&&b[4]==1&&b[12]==0);
 a[12]=0;assert(!plan_one_worker(a,b,7,0,&g,&n));
 assert(!plan_one_worker(a,b,1,0,&g,&n));
 a[4]=0;a[0x90]=8;a[0x94]=2;assert(plan_one_worker(a,b,6,4,&g,&n)==1&&b[0x94]==1&&g==0);
 a[0]=5;a[4]=1;a[8]=6;a[12]=1;a[0x90]=8;a[0x94]=1;assert(plan_one_worker(a,b,6,3,&g,&n)==1&&n==3&&g==0&&b[4]==1&&b[12]==0&&b[0x94]==0);
 return 0;}
