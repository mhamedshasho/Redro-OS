(()=>{
function create(options){
let current=1;
const switchTo=id=>{
const next=Math.max(1,Math.min(2,Number(id)||1));
current=next;
const windows=options.getWindows();
windows.forEach(win=>{win.hidden=Number(win.dataset.workspace||1)!==next||win.dataset.minimized==='true'});
const visible=[...windows.entries()].filter(([name,win])=>Number(win.dataset.workspace||1)===next&&win.dataset.minimized!=='true').sort((a,b)=>(Number(b[1].style.zIndex)||0)-(Number(a[1].style.zIndex)||0));
const active=visible.length?visible[0][0]:'';
if(active){const win=windows.get(active);win.hidden=false;win.style.zIndex=String(options.nextZ());options.setActive(active)}
else options.setActive('');
document.querySelectorAll('.workspace-switch').forEach((button,index)=>{
const selected=index+1===next;
button.classList.toggle('active',selected);
button.setAttribute('aria-pressed',String(selected));
button.setAttribute('aria-label',options.translate(index===0?'workspaceOne':'workspaceTwo'));
});
options.render();
};
const bindButtons=buttons=>Array.from(buttons).forEach((button,index)=>button.addEventListener('click',()=>switchTo(index+1)));
return Object.freeze({current:()=>current,switchTo,bindButtons});
}
window.RedroWorkspaceManager=Object.freeze({create});
})();
