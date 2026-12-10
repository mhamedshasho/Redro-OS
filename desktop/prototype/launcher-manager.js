(()=>{
function create({launcher,search,apps,onOpen}){
let category='all';
function filter(){
const query=search.value.trim().toLocaleLowerCase();
apps.querySelectorAll('button').forEach(item=>{
const categoryMatch=category==='all'||item.dataset.group===category;
const queryMatch=item.textContent.toLocaleLowerCase().includes(query);
item.hidden=!(categoryMatch&&queryMatch);
});
}
function show(open){
launcher.hidden=!open;
if(open){
search.value='';
category='all';
launcher.querySelectorAll('.categories button').forEach(button=>button.classList.toggle('active',button.dataset.category==='all'));
filter();
search.focus();
}
}
document.getElementById('home').addEventListener('click',()=>show(launcher.hidden));
document.getElementById('dockHome').addEventListener('click',()=>show(launcher.hidden));
document.getElementById('open')?.addEventListener('click',()=>show(true));
search.addEventListener('input',filter);
launcher.querySelectorAll('.categories button[data-category]').forEach(button=>button.addEventListener('click',()=>{
category=button.dataset.category;
launcher.querySelectorAll('.categories button').forEach(item=>item.classList.toggle('active',item===button));
filter();
}));
function setNativeApps(items){
apps.querySelectorAll('[data-native-app="true"]').forEach(item=>item.remove());
if(!Array.isArray(items))return;
const fragment=document.createDocumentFragment();
items.forEach(item=>{
if(!item||typeof item.desktopId!=='string'||typeof item.name!=='string')return;
if(!/^[A-Za-z0-9._+-]+\.desktop$/.test(item.desktopId)||item.name.length===0||item.name.length>120)return;
const button=document.createElement('button');
button.type='button';
button.dataset.nativeApp='true';
button.dataset.group='system';
const icon=document.createElement('span');
icon.className='app-icon native-icon';
icon.textContent='▣';
const labels=document.createElement('span');
const title=document.createElement('b');
title.textContent=item.name;
const subtitle=document.createElement('small');
subtitle.textContent='Linux application';
labels.append(title,subtitle);
button.append(icon,labels);
button.addEventListener('click',()=>onOpen(item.name,item.desktopId));
fragment.append(button);
});
apps.append(fragment);
filter();
}
return Object.freeze({show,filter,setNativeApps});
}
window.RedroLauncher=Object.freeze({create});
})();
