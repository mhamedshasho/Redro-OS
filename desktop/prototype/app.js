const launcher=document.getElementById('launcher');
const appWindow=document.getElementById('appWindow');
const descriptions={files:['Files','The native file manager will be connected in a later milestone. This preview does not access host files.'],store:['Redro Store','A trusted application catalog will be added after the package verification model is ready.'],settings:['Settings','Display, appearance, language, network, and accessibility controls are planned.'],terminal:['Terminal','A secure, explicit native launch action will be designed separately.']};
function showLauncher(value){launcher.hidden=!value;if(value){document.getElementById('search').value='';filterApps();document.getElementById('search').focus()}}
function openApp(name){const data=descriptions[name];if(!data)return;document.getElementById('appTitle').textContent=data[0];document.getElementById('appDescription').textContent=data[1];appWindow.hidden=false;showLauncher(false)}
function filterApps(){const q=document.getElementById('search').value.toLowerCase().trim();document.querySelectorAll('.apps button').forEach(item=>item.hidden=!item.textContent.toLowerCase().includes(q))}
document.getElementById('home').addEventListener('click',()=>showLauncher(launcher.hidden));
document.getElementById('dockHome').addEventListener('click',()=>showLauncher(launcher.hidden));
document.getElementById('open').addEventListener('click',()=>showLauncher(true));
document.getElementById('close').addEventListener('click',()=>showLauncher(false));
document.getElementById('closeApp').addEventListener('click',()=>appWindow.hidden=true);
document.getElementById('search').addEventListener('input',filterApps);
document.querySelectorAll('[data-app]').forEach(item=>item.addEventListener('click',()=>openApp(item.dataset.app)));
function updateClock(){document.getElementById('clock').textContent=new Intl.DateTimeFormat(undefined,{hour:'2-digit',minute:'2-digit'}).format(new Date())}
updateClock();window.setInterval(updateClock,30000);
document.addEventListener('keydown',event=>{if(event.key==='Escape'){showLauncher(false);appWindow.hidden=true}if((event.ctrlKey||event.metaKey)&&event.key.toLowerCase()==='k'){event.preventDefault();showLauncher(true)}});