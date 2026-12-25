// Vérifie avec les règles réelles du jeu que chaque niveau a une solution unique et que le minimum de coups est exact.
const fs=require('fs'),path=require('path');
const h=fs.readFileSync(path.join(__dirname,'../app/src/main/assets/index.html'),'utf8');
const core=h.match(/<script id="core">([\s\S]*?)<\/script>/)[1];
const {LEVELS,trace,solved}=new Function(core+';return {LEVELS,trace,solved}')();
let bad=0;LEVELS.forEach((L,i)=>{let par=99;const sols=new Set();
 for(let F=0;F<1<<L.n;F++)if(solved(L,trace(L,F).lit)){sols.add(F&L.used);par=Math.min(par,F.toString(2).split('1').length-1)}
 if(sols.size!==1||!sols.has(L.sol)||par!==L.par){bad++;console.log('niveau',i+1,'KO',[...sols],par,L.par)}});
console.log(LEVELS.length+' niveaux vérifiés, '+bad+' erreur(s)');process.exit(bad||LEVELS.length!==48?1:0);
