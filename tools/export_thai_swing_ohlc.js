// Dedicated AmiBroker exporter. No Rev5 files or whitelist are read.
var a=WScript.Arguments;
if(a.length<1){WScript.Echo("Usage: export_thai_swing_ohlc.js <output.csv>");WScript.Quit(1);}
var fso=new ActiveXObject("Scripting.FileSystemObject"), AB;
try{AB=new ActiveXObject("Broker.Application");}catch(e){WScript.Echo("AmiBroker COM error: "+e.message);WScript.Quit(1);}
function dk(v){var d=new Date(v);if(isNaN(d.getTime()))return "";return d.getFullYear()+"-"+("0"+(d.getMonth()+1)).slice(-2)+"-"+("0"+d.getDate()).slice(-2);}
WScript.Echo("AmiBroker: "+AB.Version+" | "+AB.DatabasePath+" | stocks="+AB.Stocks.Count);
var latest="";
for(var i=0;i<AB.Stocks.Count;i++){try{var s=AB.Stocks.Item(i),n=s.Quotations.Count;if(n>0){var k=dk(s.Quotations(n-1).Date);if(k>latest)latest=k;}}catch(e){}}
if(!latest){WScript.Echo("No valid quotation date.");WScript.Quit(2);}
WScript.Echo("Latest database date: "+latest);
var out=fso.CreateTextFile(a(0),true);out.WriteLine("symbol,date,open,high,low,close,volume");
var exported=0,stale=0,failed=0,bars=0;
for(var j=0;j<AB.Stocks.Count;j++){try{
 var st=AB.Stocks.Item(j),sym=String(st.Ticker||"").replace(/^\s+|\s+$/g,"").toUpperCase(),cnt=st.Quotations.Count;
 if(!sym||cnt<2)continue;
 if(dk(st.Quotations(cnt-1).Date)!==latest){stale++;continue;}
 var start=Math.max(0,cnt-300),rows=[];
 for(var q=start;q<cnt;q++){var x=st.Quotations(q),date=dk(x.Date);if(date)rows.push({d:date,o:Number(x.Open),h:Number(x.High),l:Number(x.Low),c:Number(x.Close),v:Number(x.Volume)});}
 if(rows.length<2||rows[rows.length-1].d!==latest){stale++;continue;}
 for(var z=0;z<rows.length;z++){var r=rows[z];out.WriteLine(sym+","+r.d+","+r.o+","+r.h+","+r.l+","+r.c+","+r.v);bars++;}
 exported++;if(exported<=15||exported%100===0)WScript.Echo(exported+" | "+sym+" | bars="+rows.length);
 }catch(e2){failed++;if(failed<=15)WScript.Echo("Read error index "+j+": "+e2.message);}}
out.Close();
WScript.Echo("Export complete | latest="+latest+" | current="+exported+" | stale="+stale+" | errors="+failed+" | bars="+bars+" | file="+a(0));
if(!exported)WScript.Quit(3);WScript.Quit(0);
