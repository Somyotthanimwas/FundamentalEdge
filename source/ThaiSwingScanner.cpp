#include "ThaiSwingScanner.h"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <cctype>
namespace {
struct B{std::string d;double h=0,l=0,c=0,v=0;};
struct R{std::string s,d,trend,signal;bool breakout=false;double c=0,e20=0,e50=0,e200=0,st=0,macd=0,ms=0,mh=0,rsi=0,vr=0,sup=0,res=0,entry=0,stop=0,t1=0,t2=0,rr1=0,rr2=0;int score=0;};
std::vector<std::string> split(const std::string&s){std::vector<std::string>v;std::string x;bool q=false;for(char c:s){if(c=='"')q=!q;else if(c==','&&!q){v.push_back(x);x.clear();}else x+=c;}v.push_back(x);return v;}
std::string trim(std::string s){auto a=s.find_first_not_of(" \t\r\n");if(a==s.npos)return "";return s.substr(a,s.find_last_not_of(" \t\r\n")-a+1);}
double val(const std::string&s){try{size_t n;double x=std::stod(s,&n);return n==s.size()&&std::isfinite(x)?x:0;}catch(...){return 0;}}
double ema(const std::vector<B>&b,size_t n,int p){double e=b[0].c,a=2.0/(p+1);for(size_t i=1;i<=n;i++)e+=a*(b[i].c-e);return e;}
double rsi(const std::vector<B>&b,size_t n){double g=0,l=0;for(size_t i=n-13;i<=n;i++){double d=b[i].c-b[i-1].c;if(d>0)g+=d;else l-=d;}return l==0?100:100-100/(1+g/l);}
double atr(const std::vector<B>&b,size_t n){double a=0;for(size_t i=1;i<=10;i++)a+=std::max({b[i].h-b[i].l,std::abs(b[i].h-b[i-1].c),std::abs(b[i].l-b[i-1].c)});a/=10;for(size_t i=11;i<=n;i++){double t=std::max({b[i].h-b[i].l,std::abs(b[i].h-b[i-1].c),std::abs(b[i].l-b[i-1].c)});a=(a*9+t)/10;}return a;}
struct M{double line=0,sig=0,hist=0;};
M macd(const std::vector<B>&b,size_t n){double e12=b[0].c,e26=b[0].c,s=0;M m;for(size_t i=1;i<=n;i++){e12+=2.0/13*(b[i].c-e12);e26+=2.0/27*(b[i].c-e26);m.line=e12-e26;s+=.2*(m.line-s);}m.sig=s;m.hist=m.line-s;return m;}
struct T{bool bull=false;double line=0;};
T supertrend(const std::vector<B>&b,size_t n){std::vector<double>tr(n+1),a(n+1),up(n+1),dn(n+1);std::vector<int>dir(n+1,1);for(size_t i=1;i<=n;i++)tr[i]=std::max({b[i].h-b[i].l,std::abs(b[i].h-b[i-1].c),std::abs(b[i].l-b[i-1].c)});for(int i=1;i<=10;i++)a[10]+=tr[i];a[10]/=10;for(size_t i=11;i<=n;i++)a[i]=(a[i-1]*9+tr[i])/10;
 for(size_t i=10;i<=n;i++){double mid=(b[i].h+b[i].l)/2,ru=mid+3*a[i],rd=mid-3*a[i];up[i]=(i>10&&b[i-1].c<=up[i-1])?std::min(ru,up[i-1]):ru;dn[i]=(i>10&&b[i-1].c>=dn[i-1])?std::max(rd,dn[i-1]):rd;if(i>10)dir[i]=dir[i-1]==1?(b[i].c<dn[i]?-1:1):(b[i].c>up[i]?1:-1);}
 return {dir[n]==1,dir[n]==1?dn[n]:up[n]};}
std::string quote(const std::string&s){std::string o="\"";for(char c:s){if(c=='"')o+="\"\"";else o+=c;}return o+"\"";}
}
bool ThaiSwingScanner::Run(const std::filesystem::path&root,const std::filesystem::path&csv){
 std::ifstream in(csv);std::string line;if(!in||!std::getline(in,line))return false;auto h=split(line);int si=-1,di=-1,hi=-1,li=-1,ci=-1,vi=-1;
 for(size_t i=0;i<h.size();i++){std::string x=trim(h[i]);std::transform(x.begin(),x.end(),x.begin(),[](unsigned char c){return char(std::tolower(c));});if(x=="symbol")si=i;else if(x=="date")di=i;else if(x=="high")hi=i;else if(x=="low")li=i;else if(x=="close")ci=i;else if(x=="volume")vi=i;}
 if(std::min({si,di,hi,li,ci,vi})<0){std::cerr<<"Missing OHLC columns.\n";return false;}
 std::map<std::string,std::vector<B>> data;
 while(std::getline(in,line)){if(trim(line).empty())continue;auto f=split(line);if(int(f.size())<=std::max({si,di,hi,li,ci,vi}))continue;B b;b.d=trim(f[di]);b.h=val(f[hi]);b.l=val(f[li]);b.c=val(f[ci]);b.v=val(f[vi]);if(b.c>0&&b.l>0&&b.h>=b.l)data[trim(f[si])].push_back(b);}
 std::vector<R> rows;size_t shortN=0;
 for(auto&kv:data){auto&b=kv.second;std::sort(b.begin(),b.end(),[](const B&a,const B&c){return a.d<c.d;});b.erase(std::unique(b.begin(),b.end(),[](const B&a,const B&c){return a.d==c.d;}),b.end());if(b.size()<205){shortN++;continue;}size_t n=b.size()-1;double c=b[n].c,a=atr(b,n),r=rsi(b,n);if(a<=0)continue;double e20=ema(b,n,20),e50=ema(b,n,50),e200=ema(b,n,200);M m=macd(b,n),mp=macd(b,n-1);T t=supertrend(b,n);double av=0;for(size_t j=n-20;j<n;j++)av+=b[j].v;av/=20;double vr=av>0?b[n].v/av:0,sup=b[n-20].l,res=b[n-20].h;for(size_t j=n-19;j<n;j++){sup=std::min(sup,b[j].l);res=std::max(res,b[j].h);}
 R x;x.s=kv.first;x.d=b[n].d;x.c=c;x.e20=e20;x.e50=e50;x.e200=e200;x.st=t.line;x.trend=t.bull?"BULLISH":"BEARISH";x.macd=m.line;x.ms=m.sig;x.mh=m.hist;x.rsi=r;x.vr=vr;x.sup=sup;x.res=res;x.entry=c;x.stop=(t.line>0&&t.line<c)?std::max(t.line,c*0.95):c*0.95;double risk=c-x.stop;x.t1=c+2*risk;x.t2=c+3*risk;x.rr1=2;x.rr2=3;
 if(c>e20)x.score+=10;if(e20>e50)x.score+=15;if(e50>e200)x.score+=15;if(t.bull)x.score+=15;if(m.hist>0)x.score+=10;if(m.hist>mp.hist)x.score+=5;if(r>=50&&r<=70)x.score+=10;if(vr>=1.2)x.score+=10;x.breakout=(res>0&&c>res);if(x.breakout)x.score+=10;x.signal=(x.score>=65&&t.bull&&c>e20&&e20>e50&&r>=50)?"WATCH_BUY":"WATCH";rows.push_back(x);}
 std::sort(rows.begin(),rows.end(),[](const R&a,const R&b){return a.score>b.score;});auto outpath=root/"Data"/"thai_swing_results.csv";std::ofstream out(outpath);if(!out)return false;
 out<<"symbol,date,close,signal,score,trend,breakout,ema20,ema50,ema200,supertrend,macd,macd_signal,macd_hist,rsi14,volume_ratio_20d,support_20d,resistance_20d,entry,stop,target1,target2,risk_reward_1,risk_reward_2\n"<<std::fixed<<std::setprecision(4);
 for(auto&x:rows)out<<quote(x.s)<<','<<x.d<<','<<x.c<<','<<x.signal<<','<<x.score<<','<<x.trend<<','<<(x.breakout?"YES":"NO")<<','<<x.e20<<','<<x.e50<<','<<x.e200<<','<<x.st<<','<<x.macd<<','<<x.ms<<','<<x.mh<<','<<x.rsi<<','<<x.vr<<','<<x.sup<<','<<x.res<<','<<x.entry<<','<<x.stop<<','<<x.t1<<','<<x.t2<<','<<x.rr1<<','<<x.rr2<<'\n';
 out.close();std::cout<<"Current symbols exported: "<<data.size()<<"\nScanned (>=205 bars): "<<rows.size()<<"\nShort history skipped: "<<shortN<<"\nOutput: "<<outpath<<'\n';return bool(out);
}
