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
return Object.freeze({show,filter});
}
window.RedroLauncher=Object.freeze({create});
})();
