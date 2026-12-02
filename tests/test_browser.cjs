const fs=require('fs'),path=require('path'),vm=require('vm'),assert=require('assert/strict');
const root=path.resolve(__dirname,'..');
const html=fs.readFileSync(path.join(root,'demo/index.html'),'utf8');
const js=html.match(/<script>([\s\S]*?)<\/script>/)[1];
// Test the actual browser function in isolation, without DOM code.
const source=js.split('const $=')[0];
const ctx=vm.createContext({});vm.runInContext(source,ctx);
const cases=fs.readFileSync(path.join(__dirname,'cases.csv'),'utf8').trim().split(/\r?\n/).slice(1);
for(const line of cases){const [name,pa,ready,metal,valid,low,alarm,message]=line.split(',');const r=ctx.evaluateAlert(+pa,ready==='1',metal==='1');assert.equal(r.valid,valid==='1',name);assert.equal(r.low,low==='1',name);assert.equal(r.alarm,alarm==='1',name);assert.equal(r.message,message,name);console.log('PASS '+name);}
assert.equal(ctx.evaluateAlert(NaN,true,false).valid,false);assert.equal(ctx.evaluateAlert(89632.5,true,false).valid,false);
console.log(cases.length+' shared JavaScript cases plus 2 invalid-input cases passed');
