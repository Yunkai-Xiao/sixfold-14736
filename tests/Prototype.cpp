#include <cassert>
#include <array>
#include <algorithm>
#include <cmath>
#include <iostream>
struct Point{
 double x=0,y=0;
 Point operator+(Point b)const{return {x+b.x,y+b.y};}
 Point operator-(Point b)const{return {x-b.x,y-b.y};}
 Point operator*(double k)const{return {x*k,y*k};}
 double norm()const{return x*x+y*y;}
 double dot(Point b)const{return x*b.x+y*b.y;}
};
bool segment(Point u,Point v){
 double t=std::clamp(-u.dot(v-u)/(v-u).norm(),0.,1.);
 return (u+(v-u)*t).norm()<=5.*5.;
}
struct Result{int hits=0,masked=0;};
const double tau=6.283185307179586;
int checks=0;
Result burst(int t,int shift,int drift,int offset=0){
 std::array<Point,5>targets={Point{155,88},Point{127.5,135.63},Point{55,88},Point{124,46.43},Point{79,139}};
 std::array<Point,5>moves={Point{-.57,.35},Point{.35,-.68},Point{-.18,.45},Point{.31,.75},Point{0,0}};
 Point source={10.+3*t,88.+offset};
 Result r;
 for(int k=0;k<5;k++){
  bool hit=false,ends=false;
  for(int i=0;i<6;i++){
   auto a=tau*(i/6.+(t-30+shift)/120.);
   Point ray={cos(a)*11,sin(a)*11};
   Point rel=source-targets[k]-moves[k]*(t-35+drift);
   Point v=ray-moves[k];
   bool swept=false;
   for(int f=0;f<7;f++){
    auto u=rel+v*f;auto w=u+v;
    if(segment(u,w))swept=true;
    if(w.norm()<=25)ends=true;
   }
   ++checks;assert(swept==segment(rel,rel+v*7));
   hit|=swept;
  }
  if(hit)r.hits|=1<<k;
  if(ends)r.masked|=1<<k;
 }
 return r;
}
int main(){
 for(int tide:{0,5,11}){
  int all=0,good=0,wrong=0;
  for(int t=4;t<=56;t++)for(int phase=-10;phase<=9;phase++){
   Result x=burst(t,phase,tide);
   if((x.hits&15)==15){all++;good+=x.hits==15;if(x.hits==15&&good<=5)std::cout<<" clear "<<t<<","<<phase;}
   wrong+=x.masked!=x.hits;
  }
  std::cout<<" drift "<<tide<<" four "<<all<<" safe "<<good<<" alias "<<wrong<<"\n";
  for(int t=28;t<=32;t++){auto x=burst(t,0,tide);std::cout<<t<<" "<<x.hits<<" vs "<<x.masked<<"; ";}
  std::cout<<"\n";
 }
 std::cout<<"chart checks "<<checks<<"\n";
 for(int shift=-12;shift<=12;shift++){
  int n=0;
  for(int t=4;t<=56;t++)for(int a=-10;a<10;a++){
   auto h=burst(t,a,11,shift);
   if(h.hits==15){n++;if(n==1)std::cout<<"Y "<<shift<<" first "<<t<<" "<<a<<"\n";}
   if(!shift&&burst(t,a,0).hits==31)std::cout<<"friendly "<<t<<" "<<a<<"\n";
  }
 }
 std::cout<<"checks "<<checks<<"\n";
}
