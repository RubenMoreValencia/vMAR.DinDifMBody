#include <vmar_dindifmbody/physical.h>
#include <stdio.h>
#include <math.h>
int main(void){vmar_cin_body b[2]={{1,SIZE_MAX,VMAR_CIN_FIXED},{2,0,VMAR_CIN_REVOLUTE}};vmar_geo_se3 h[2]={{.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=1,.from_frame=1},{.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=1,.from_frame=2}};double axes[6]={0,0,0,0,0,1};vmar_dmb_properties p={.frame=2,.present=1,.mass=2,.center={0,-.8,0},.central={.15,0,0,0,.15,0,0,0,.2}};vmar_dmb_model m;vmar_dmb_detail d;if(vmar_dmb_build(b,2,axes,6,h,2,&p,1,&m,&d))return 1;vmar_dmb_physical body;if(vmar_dmb_get(&m,2,&body))return 2;double expected=.2+2*.8*.8;if(fabs(body.spatial[14]-expected)>1e-12)return 3;printf("PHY-14 PASS Izz=%.12g reference=%.12g nq=%zu\n",body.spatial[14],expected,m.dim.nq);return 0;}
