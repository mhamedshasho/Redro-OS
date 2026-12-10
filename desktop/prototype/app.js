const launcher=document.getElementById('launcher');
const appWindow=document.getElementById('appWindow');
const title=document.getElementById('appTitle');
const search=document.getElementById('search');
const apps=document.getElementById('apps');
const toast=document.getElementById('toast');
const translations={
en:{thisPc:'This PC',trash:'Recycle Bin',home:'Home',store:'Redro Store',motto:'Lightweight • Powerful • Yours',demoStats:'Illustrative preview values',user:'Redro User',welcome:'Welcome back!',search:'Search applications...',allApps:'All Apps',internet:'Internet',multimedia:'Multimedia',graphics:'Graphics',productivity:'Productivity',systemTools:'System Tools',settings:'Settings',power:'Power',appsGames:'Apps & Games',webBrowser:'Web Browser',files:'Files',fileManager:'File Manager',terminal:'Terminal',commandLine:'Command Line',systemSettings:'System Settings',officeSuite:'Office Suite',imageViewer:'Image Viewer',viewPictures:'View Pictures',assistant:'Smart Assistant',lock:'Lock',restart:'Restart',shutdown:'Shut Down',desktop:'Desktop',documents:'Documents',downloads:'Downloads',music:'Music',pictures:'Pictures',videos:'Videos',sixItems:'6 items',settingsTitle:'Desktop Settings',settingsDescription:'Personalize your Redro desktop.',language:'Interface language',appearance:'Appearance',dark:'Dark mode',light:'Light mode',filesTitle:'Home',filesDescription:'This is a visual file manager preview. Real filesystem access will be connected through the native system bridge.',storeTitle:'Redro Store',storeDescription:'Your application library will appear here when the package and update system is ready.',terminalTitle:'Terminal',terminalDescription:'The terminal is not connected in this preview. Redro will use a separately permissioned native terminal application.',browserTitle:'Firefox',browserDescription:'The browser application will be launched by the native desktop host when integration is implemented.',officeTitle:'LibreOffice',officeDescription:'Office applications will be launched as native Linux applications.',imagesTitle:'Image Viewer',imagesDescription:'The image viewer is a visual preview in this build.',aiTitle:'Redro AI',aiDescription:'Redro AI is optional and will not run as an always-on background service.',powerMessage:'Power controls are not connected in this preview.',lockMessage:'Screen locking will be connected to the Linux session.',restartMessage:'Restart is not connected in this preview.',shutdownMessage:'Shut down is not connected in this preview.',languageChanged:'Language updated',workspaceMessage:'Workspace switching is a visual preview.',workspaceOne:'Workspace 1',workspaceTwo:'Workspace 2',workspaceSwitched:'Switched to workspace ',wallpaper:'Desktop wallpaper',logoText:'Logo text',logoImage:'Logo image',resetBranding:'Reset desktop appearance',accentColor:'Accent color',iconSize:'Desktop icon size',profiles:'Saved themes',profileName:'Theme name',saveProfile:'Save current theme',applyProfile:'Apply selected theme',deleteProfile:'Delete selected theme',profileNameRequired:'Enter a theme name first.',profileApplied:'Theme applied.',profileSaved:'Theme saved.',profileDeleted:'Theme deleted.',profileLimit:'You can save up to 12 themes.',saveFailed:'Could not save this image. Try a smaller file.',saveSuccess:'Customization saved locally.',invalidImage:'Choose a valid image file.'},
ar:{thisPc:'هذا الكمبيوتر',trash:'سلة المحذوفات',home:'الرئيسية',store:'متجر ريدرو',motto:'خفيف • قوي • ملكك',demoStats:'قيم توضيحية للمعاينة',user:'مستخدم ريدرو',welcome:'أهلاً بعودتك!',search:'ابحث عن التطبيقات...',allApps:'كل التطبيقات',internet:'الإنترنت',multimedia:'الوسائط',graphics:'الرسوميات',productivity:'الإنتاجية',systemTools:'أدوات النظام',settings:'الإعدادات',power:'الطاقة',appsGames:'تطبيقات وألعاب',webBrowser:'متصفح ويب',files:'الملفات',fileManager:'مدير الملفات',terminal:'الطرفية',commandLine:'سطر الأوامر',systemSettings:'إعدادات النظام',officeSuite:'حزمة مكتبية',imageViewer:'عارض الصور',viewPictures:'عرض الصور',assistant:'مساعد ذكي',lock:'قفل',restart:'إعادة التشغيل',shutdown:'إيقاف التشغيل',desktop:'سطح المكتب',documents:'المستندات',downloads:'التنزيلات',music:'الموسيقى',pictures:'الصور',videos:'الفيديوهات',sixItems:'6 عناصر',settingsTitle:'إعدادات سطح المكتب',settingsDescription:'خصص سطح مكتب ريدرو كما تحب.',language:'لغة الواجهة',appearance:'المظهر',dark:'الوضع الداكن',light:'الوضع الفاتح',filesTitle:'الرئيسية',filesDescription:'هذه معاينة مرئية لمدير الملفات. سيتم ربط ملفات النظام عبر الجسر الأصلي لاحقاً.',storeTitle:'متجر ريدرو',storeDescription:'ستظهر مكتبة التطبيقات عند اكتمال نظام الحزم والتحديثات.',terminalTitle:'الطرفية',terminalDescription:'الطرفية غير متصلة في هذه المعاينة. سيتم تشغيل تطبيق طرفية أصلي بصلاحيات منفصلة.',browserTitle:'فايرفوكس',browserDescription:'سيتم تشغيل المتصفح كتطبيق Linux أصلي عند تنفيذ الربط.',officeTitle:'LibreOffice',officeDescription:'سيتم تشغيل التطبيقات المكتبية كتطبيقات Linux أصلية.',imagesTitle:'عارض الصور',imagesDescription:'عارض الصور هنا مجرد معاينة مرئية.',aiTitle:'ريدرو AI',aiDescription:'الذكاء الاصطناعي اختياري ولن يعمل كخدمة دائمة في الخلفية.',powerMessage:'أدوات الطاقة غير متصلة في هذه المعاينة.',lockMessage:'سيتم ربط قفل الشاشة بجلسة Linux.',restartMessage:'إعادة التشغيل غير متصلة في هذه المعاينة.',shutdownMessage:'إيقاف التشغيل غير متصل في هذه المعاينة.',languageChanged:'تم تحديث اللغة',workspaceMessage:'تبديل مساحات العمل مجرد معاينة مرئية.',workspaceOne:'مساحة العمل 1',workspaceTwo:'مساحة العمل 2',workspaceSwitched:'تم الانتقال إلى مساحة العمل ',wallpaper:'خلفية سطح المكتب',logoText:'نص الشعار',logoImage:'صورة الشعار',resetBranding:'إعادة ضبط مظهر سطح المكتب',accentColor:'لون التمييز',iconSize:'حجم أيقونات سطح المكتب',profiles:'المظاهر المحفوظة',profileName:'اسم المظهر',saveProfile:'حفظ المظهر الحالي',applyProfile:'تطبيق المظهر المحدد',deleteProfile:'حذف المظهر المحدد',profileNameRequired:'أدخل اسم المظهر أولاً.',profileApplied:'تم تطبيق المظهر.',profileSaved:'تم حفظ المظهر.',profileDeleted:'تم حذف المظهر.',profileLimit:'يمكنك حفظ 12 مظهراً كحد أقصى.',saveFailed:'تعذر حفظ الصورة. جرّب ملفاً أصغر.',saveSuccess:'تم حفظ التخصيص محلياً.',invalidImage:'اختر ملف صورة صالحاً.'}
};
let language='en';
let category='all';
let light=false;
const runningApps=new Map();
let activeApp='files';
const appData={files:['filesTitle','filesDescription'],store:['storeTitle','storeDescription'],terminal:['terminalTitle','terminalDescription'],browser:['browserTitle','browserDescription'],office:['officeTitle','officeDescription'],images:['imagesTitle','imagesDescription'],ai:['aiTitle','aiDescription']};
const brandingKeys={wallpaper:'redro-wallpaper',logoText:'redro-logo-text',logoImage:'redro-logo-image',accent:'redro-accent',iconScale:'redro-icon-scale'};
const profileStorageKey='redro-theme-profiles';
function readBranding(key){try{return localStorage.getItem(key)||''}catch{return ''}}
function readThemeProfiles(){try{const value=JSON.parse(localStorage.getItem(profileStorageKey)||'[]');return Array.isArray(value)?value.filter(item=>item&&typeof item.name==='string'&&item.settings&&typeof item.settings==='object'):[]}catch{return []}}
function captureTheme(){const settings={};Object.entries(brandingKeys).forEach(([name,key])=>settings[name]=readBranding(key));settings.light=light;return settings}
function applyThemeProfile(profile){try{Object.entries(brandingKeys).forEach(([name,key])=>{const value=profile.settings[name];if(value)localStorage.setItem(key,value);else localStorage.removeItem(key)});light=!!profile.settings.light;document.documentElement.dataset.theme=light?'light':'dark';applyBranding();notify(t('profileApplied'))}catch{notify(t('saveFailed'))}}
function saveThemeProfile(name){const clean=name.trim().slice(0,24);if(!clean){notify(t('profileNameRequired'));return false}const profiles=readThemeProfiles();const profile={name:clean,settings:captureTheme()};const index=profiles.findIndex(item=>item.name.toLocaleLowerCase()===clean.toLocaleLowerCase());if(index>=0)profiles[index]=profile;else if(profiles.length>=12){notify(t('profileLimit'));return false}else profiles.push(profile);try{localStorage.setItem(profileStorageKey,JSON.stringify(profiles));return true}catch{notify(t('saveFailed'));return false}}
function applyBranding(){
const accent=readBranding(brandingKeys.accent)||'#ed102e';
const iconScale=Number(readBranding(brandingKeys.iconScale)||'1');
document.documentElement.style.setProperty('--user-accent',accent);
document.documentElement.style.setProperty('--desktop-icon-scale',String(Math.max(.8,Math.min(1.25,iconScale))));
const wallpaper=readBranding(brandingKeys.wallpaper);
const logoText=readBranding(brandingKeys.logoText)||'R';
const logoImage=readBranding(brandingKeys.logoImage);
const workspace=document.querySelector('.workspace');
workspace.style.backgroundImage=wallpaper?'linear-gradient(#08070a55,#08070a55),url('+JSON.stringify(wallpaper)+')':'';
workspace.style.backgroundSize=wallpaper?'cover':'';workspace.style.backgroundPosition='center';
['.wallpaper-glow','.wallpaper-orb','.wallpaper-mountains','.wallpaper-castle'].forEach(selector=>{const node=document.querySelector(selector);if(node)node.hidden=!!wallpaper});
document.querySelectorAll('.hero-logo,.brand-mark,.profile-logo,.dock-logo').forEach(node=>{node.textContent=logoImage?'':logoText;node.style.backgroundImage=logoImage?'url('+JSON.stringify(logoImage)+')':'';node.style.backgroundSize='contain';node.style.backgroundPosition='center';node.style.backgroundRepeat='no-repeat';node.style.color=logoImage?'transparent':'';node.style.textShadow=logoImage?'none':''});
}
function saveBrandImage(file,key){if(!file)return;if(!file.type.startsWith('image/')){notify(t('invalidImage'));return}if(file.size>2500000){notify(t('saveFailed'));return}const reader=new FileReader();reader.onload=()=>{try{localStorage.setItem(key,reader.result);applyBranding();notify(t('saveSuccess'))}catch{notify(t('saveFailed'))}};reader.onerror=()=>notify(t('saveFailed'));reader.readAsDataURL(file)}
function t(key){return translations[language][key]||key}
function notify(message){toast.textContent=message;toast.hidden=false;window.clearTimeout(notify.timer);notify.timer=window.setTimeout(()=>toast.hidden=true,2600)}
function translate(){
document.getElementById('languageButton').textContent=language==='en'?'عربي':'English';
document.documentElement.lang=language;
document.documentElement.dir=language==='ar'?'rtl':'ltr';
document.querySelectorAll('[data-i18n]').forEach(node=>{node.textContent=t(node.dataset.i18n)});
document.querySelectorAll('[data-i18n-placeholder]').forEach(node=>{node.placeholder=t(node.dataset.i18nPlaceholder)});
document.querySelectorAll('.file-grid small,.file-sidebar button span').forEach(node=>{const key=node.dataset.key;if(key)node.textContent=t(key)});
filterApps();
if(typeof renderRunningApps==='function')renderRunningApps();
if(title.dataset.app==='settings'&&!appWindow.hidden)renderSettings();
}
function showLauncher(open){launcher.hidden=!open;if(open){search.value='';category='all';document.querySelectorAll('.categories button').forEach(button=>button.classList.toggle('active',button.dataset.category==='all'));filterApps();search.focus()}}
function filterApps(){
const query=search.value.trim().toLocaleLowerCase();
apps.querySelectorAll('button').forEach(item=>{
const categoryMatch=category==='all'||item.dataset.group===category;
const queryMatch=item.textContent.toLocaleLowerCase().includes(query);
item.hidden=!(categoryMatch&&queryMatch);
});
}
function renderSettings(){
title.textContent=t('settingsTitle');
title.dataset.app='settings';
const content=document.createElement('div');
content.className='settings-content';
const intro=document.createElement('p');
intro.textContent=t('settingsDescription');
const languageLabel=document.createElement('label');
languageLabel.textContent=t('language');
const languageSelect=document.createElement('select');
[['en','English'],['ar','العربية']].forEach(([value,label])=>{const option=document.createElement('option');option.value=value;option.textContent=label;option.selected=language===value;languageSelect.append(option)});
languageSelect.addEventListener('change',event=>{language=event.target.value;translate();notify(t('languageChanged'))});
languageLabel.append(languageSelect);
const themeLabel=document.createElement('label');
themeLabel.textContent=t('appearance');
const themeButton=document.createElement('button');
themeButton.className='theme-toggle';
themeButton.textContent=light?t('light'):t('dark');
themeButton.addEventListener('click',()=>{light=!light;document.documentElement.dataset.theme=light?'light':'dark';themeButton.textContent=light?t('light'):t('dark')});
themeLabel.append(themeButton);
content.append(intro,languageLabel,themeLabel);
appWindow.querySelector('.window-toolbar').hidden=true;
const current=appWindow.querySelector('.settings-content')||appWindow.querySelector('.file-layout')||appWindow.querySelector('.app-placeholder');
if(current)current.replaceWith(content);
}
function restoreFilesWindow(){
appWindow.querySelector('.window-toolbar').hidden=false;
const old=appWindow.querySelector('.settings-content');
if(old){const layout=document.createElement('div');layout.className='file-layout';layout.innerHTML='<nav class="file-sidebar"><button class="selected">⌂ <span data-key="home">'+t('home')+'</span></button><button>▣ <span data-key="desktop">'+t('desktop')+'</span></button><button>▤ <span data-key="documents">'+t('documents')+'</span></button><button>⇩ <span data-key="downloads">'+t('downloads')+'</span></button><button>♫ <span data-key="music">'+t('music')+'</span></button><button>▧ <span data-key="pictures">'+t('pictures')+'</span></button><button>▶ <span data-key="videos">'+t('videos')+'</span></button><button>▤ <span data-key="trash">'+t('trash')+'</span></button></nav><div class="file-grid"><button><span>▶</span><small data-key="desktop">'+t('desktop')+'</small></button><button><span>▤</span><small data-key="documents">'+t('documents')+'</small></button><button><span>▰</span><small data-key="downloads">'+t('downloads')+'</small></button><button><span>♫</span><small data-key="music">'+t('music')+'</small></button><button><span>▧</span><small data-key="pictures">'+t('pictures')+'</small></button><button><span>▶</span><small data-key="videos">'+t('videos')+'</small></button></div></div>';old.replaceWith(layout);}}
function appLabel(name){
const keys={files:'files',store:'store',terminal:'terminal',browser:'browser',office:'officeSuite',images:'imageViewer',ai:'assistant',settings:'settings'};
return t(keys[name]||name);
}
function renderRunningApps(){
const host=document.getElementById('runningApps');
host.replaceChildren();
runningApps.forEach((state,name)=>{
const button=document.createElement('button');
button.type='button';
button.className='running-app'+(name===activeApp&&!appWindow.hidden?' active':'');
button.textContent=appLabel(name);
button.title=appLabel(name);
button.setAttribute('aria-label',appLabel(name));
button.addEventListener('click',()=>{
if(name===activeApp&&!appWindow.hidden){appWindow.hidden=true;renderRunningApps();return}
openApp(name);
});
host.append(button);
});
}
function openApp(name){
if(name==='trash')name='files';
if(['power','lock','restart','shutdown'].includes(name)){const key={power:'powerMessage',lock:'lockMessage',restart:'restartMessage',shutdown:'shutdownMessage'}[name];notify(t(key));return}
runningApps.set(name,true);
activeApp=name;
restoreFilesWindow();
if(name==='settings'){renderSettings();appWindow.hidden=false;showLauncher(false);renderRunningApps();return}
const data=appData[name];
if(data){title.textContent=t(data[0]);title.dataset.app=name;appWindow.querySelector('.file-layout').innerHTML='<div class="app-placeholder">'+t(data[1])+'</div>';appWindow.hidden=false;showLauncher(false);renderRunningApps();return}
}

document.getElementById('home').addEventListener('click',()=>showLauncher(launcher.hidden));
document.getElementById('dockHome').addEventListener('click',()=>showLauncher(launcher.hidden));
document.getElementById('open')?.addEventListener('click',()=>showLauncher(true));
document.getElementById('closeApp').addEventListener('click',()=>{
runningApps.delete(activeApp);
const next=[...runningApps.keys()].at(-1);
if(next)openApp(next);else{appWindow.hidden=true;renderRunningApps()}
});
document.getElementById('minimizeApp').addEventListener('click',()=>{appWindow.hidden=true;renderRunningApps()});
let savedWindowGeometry=null;
let activePointer=null;
function setWindowGeometry(rect){
const area=document.querySelector('.workspace').getBoundingClientRect();
appWindow.style.left=Math.max(0,rect.left-area.left)+'px';
appWindow.style.top=Math.max(0,rect.top-area.top)+'px';
appWindow.style.right='auto';
appWindow.style.bottom='auto';
appWindow.style.width=Math.max(280,Math.min(rect.width,area.width))+'px';
appWindow.style.height=Math.max(190,Math.min(rect.height,area.height))+'px';
}
function beginWindowDrag(event){
if(event.button!==0||appWindow.classList.contains('maximized')||event.target.closest('button'))return;
const rect=appWindow.getBoundingClientRect();
const startX=event.clientX;
const startY=event.clientY;
const startLeft=rect.left;
const startTop=rect.top;
activePointer={id:event.pointerId,move:moveEvent=>{
const area=document.querySelector('.workspace').getBoundingClientRect();
const width=appWindow.offsetWidth;
const height=appWindow.offsetHeight;
const left=Math.max(area.left,Math.min(startLeft+moveEvent.clientX-startX,area.right-width));
const top=Math.max(area.top,Math.min(startTop+moveEvent.clientY-startY,area.bottom-48));
setWindowGeometry({left,top,width,height});
}};
event.currentTarget.setPointerCapture(event.pointerId);
}
function beginWindowResize(event){
if(event.button!==0||appWindow.classList.contains('maximized'))return;
event.preventDefault();
const rect=appWindow.getBoundingClientRect();
const startX=event.clientX;
const startY=event.clientY;
activePointer={id:event.pointerId,move:moveEvent=>{
const area=document.querySelector('.workspace').getBoundingClientRect();
const width=Math.max(300,Math.min(rect.width+moveEvent.clientX-startX,area.right-rect.left));
const height=Math.max(210,Math.min(rect.height+moveEvent.clientY-startY,area.bottom-rect.top));
setWindowGeometry({left:rect.left,top:rect.top,width,height});
}};
event.currentTarget.setPointerCapture(event.pointerId);
}
function moveWindowPointer(event){
if(activePointer&&activePointer.id===event.pointerId)activePointer.move(event);
}
function endWindowPointer(event){
if(activePointer&&activePointer.id===event.pointerId)activePointer=null;
}
const windowTitle=appWindow.querySelector('.window-title');
const resizeHandle=document.getElementById('windowResizeHandle');
windowTitle.addEventListener('pointerdown',beginWindowDrag);
windowTitle.addEventListener('pointermove',moveWindowPointer);
windowTitle.addEventListener('pointerup',endWindowPointer);
windowTitle.addEventListener('pointercancel',endWindowPointer);
resizeHandle.addEventListener('pointerdown',beginWindowResize);
resizeHandle.addEventListener('pointermove',moveWindowPointer);
resizeHandle.addEventListener('pointerup',endWindowPointer);
resizeHandle.addEventListener('pointercancel',endWindowPointer);
appWindow.addEventListener('pointerdown',()=>{document.querySelectorAll('.app-window').forEach(item=>item.style.zIndex='6');appWindow.style.zIndex='7'});
document.getElementById('maximizeApp').addEventListener('click',()=>{
if(!appWindow.classList.contains('maximized')){
const rect=appWindow.getBoundingClientRect();
const area=document.querySelector('.workspace').getBoundingClientRect();
savedWindowGeometry={left:rect.left-area.left,top:rect.top-area.top,width:rect.width,height:rect.height};
appWindow.classList.add('maximized');
}else{
appWindow.classList.remove('maximized');
if(savedWindowGeometry)setWindowGeometry({left:document.querySelector('.workspace').getBoundingClientRect().left+savedWindowGeometry.left,top:document.querySelector('.workspace').getBoundingClientRect().top+savedWindowGeometry.top,width:savedWindowGeometry.width,height:savedWindowGeometry.height});
savedWindowGeometry=null;
}
});
document.getElementById('powerButton').addEventListener('click',()=>notify(t('powerMessage')));
search.addEventListener('input',filterApps);
document.querySelectorAll('.categories button[data-category]').forEach(button=>button.addEventListener('click',()=>{category=button.dataset.category;document.querySelectorAll('.categories button').forEach(item=>item.classList.toggle('active',item===button));filterApps()}));
document.querySelectorAll('[data-app]').forEach(item=>item.addEventListener('click',()=>openApp(item.dataset.app)));

function updateClock(){
const now=new Date();
const locale=language==='ar'?'ar':'en-US';
const time=new Intl.DateTimeFormat(locale,{hour:'2-digit',minute:'2-digit'}).format(now);
const date=new Intl.DateTimeFormat(locale,{month:'short',day:'numeric',year:'numeric'}).format(now);
const full=new Intl.DateTimeFormat(locale,{weekday:'long',month:'short',day:'numeric',year:'numeric'}).format(now);
document.getElementById('clock').textContent=time;
document.getElementById('widgetClock').textContent=new Intl.DateTimeFormat(locale,{hour:'2-digit',minute:'2-digit',hour12:false}).format(now);
document.getElementById('ampm').textContent=new Intl.DateTimeFormat(locale,{hour:'numeric',hour12:true}).formatToParts(now).find(part=>part.type==='dayPeriod')?.value||'';
document.getElementById('date').textContent=date;
document.getElementById('fullDate').textContent=full;
document.getElementById('dockTime').innerHTML=time+'<br>'+date;
}
document.addEventListener('keydown',event=>{if(event.key==='Escape'){showLauncher(false);appWindow.hidden=true;renderRunningApps()}if((event.ctrlKey||event.metaKey)&&event.key.toLowerCase()==='k'){event.preventDefault();showLauncher(true)}});
document.getElementById('languageButton')?.addEventListener('click',()=>{language=language==='en'?'ar':'en';translate();updateClock()});
document.getElementById('languageButton')?.addEventListener('click',()=>notify(t('languageChanged')));
document.getElementById('apps').querySelectorAll('button').forEach(button=>button.addEventListener('dblclick',()=>openApp(button.dataset.app)));
translate();
applyBranding();
updateClock();
window.setInterval(updateClock,30000);
appWindow.hidden=false;
launcher.hidden=false;
runningApps.set('files',true);
activeApp='files';
title.dataset.app='files';
renderRunningApps();


const redroWorkspace=document.querySelector('.workspace');
const redroTemplate=document.getElementById('appWindow').cloneNode(true);
const redroWindows=new Map();
let redroActive='files';
let redroCurrentWorkspace=1;
let redroZ=20;
function redroSwitchWorkspace(id){
const next=Math.max(1,Math.min(2,Number(id)||1));
redroCurrentWorkspace=next;
redroWindows.forEach((win,name)=>{win.hidden=Number(win.dataset.workspace||1)!==next||win.dataset.minimized==='true'});
const visible=[...redroWindows.entries()].filter(([name,win])=>Number(win.dataset.workspace||1)===next&&win.dataset.minimized!=='true');
redroActive=visible.length?visible[visible.length-1][0]:'';
if(redroActive){const win=redroWindows.get(redroActive);win.hidden=false;win.style.zIndex=String(++redroZ);activeApp=redroActive;}
document.querySelectorAll('.workspace-switch').forEach((button,index)=>{
const active=index+1===next;
button.classList.toggle('active',active);
button.setAttribute('aria-pressed',String(active));
button.setAttribute('aria-label',t(index===0?'workspaceOne':'workspaceTwo'));
});
renderRunningApps();
}
document.querySelectorAll('.workspace-switch').forEach((button,index)=>button.addEventListener('click',()=>redroSwitchWorkspace(index+1)));
function redroLabel(name){return appLabel(name)}
function redroFocus(name){
const win=redroWindows.get(name);
if(!win)return;
const workspace=Number(win.dataset.workspace||1);
if(workspace!==redroCurrentWorkspace)redroSwitchWorkspace(workspace);
redroWindows.forEach((item,key)=>{item.style.zIndex=key===name?String(++redroZ):item.style.zIndex});
win.dataset.minimized='false';
win.hidden=false;
redroActive=name;
activeApp=name;
renderRunningApps();
}
function redroClose(name){
const win=redroWindows.get(name);
if(!win)return;
win.remove();
redroWindows.delete(name);
runningApps.delete(name);
const next=[...redroWindows.entries()].filter(([key,item])=>Number(item.dataset.workspace||1)===redroCurrentWorkspace&&item.dataset.minimized!=='true').map(([key])=>key).at(-1);
if(next)redroFocus(next);
else{redroActive='';renderRunningApps()}
}
function redroBindWindow(win,name){
win.querySelectorAll('[id]').forEach(node=>node.removeAttribute('id'));
const heading=win.querySelector('.window-title b');
const toolbar=win.querySelector('.window-toolbar');
const body=win.querySelector('.file-layout');
heading.textContent=name==='settings'?t('settingsTitle'):t((appData[name]||appData.files)[0]);
if(name!=='files'){
toolbar.hidden=true;
body.innerHTML='<div class="app-placeholder"></div>';
body.querySelector('.app-placeholder').textContent=t((appData[name]||appData.files)[1]);
}
if(name==='settings'){
body.innerHTML='';
const panel=document.createElement('div');
panel.className='settings-content';
const intro=document.createElement('p');
intro.textContent=t('settingsDescription');
const languageLabel=document.createElement('label');
languageLabel.textContent=t('language');
const languageSelect=document.createElement('select');
[['en','English'],['ar','العربية']].forEach(([value,label])=>{const option=document.createElement('option');option.value=value;option.textContent=label;option.selected=language===value;languageSelect.append(option)});
languageSelect.addEventListener('change',event=>{language=event.target.value;translate();languageSelect.value=language});
languageLabel.append(languageSelect);
const themeLabel=document.createElement('label');
themeLabel.textContent=t('appearance');
const themeButton=document.createElement('button');
themeButton.className='theme-toggle';
themeButton.textContent=light?t('light'):t('dark');
themeButton.addEventListener('click',()=>{light=!light;document.documentElement.dataset.theme=light?'light':'dark';themeButton.textContent=light?t('light'):t('dark')});
themeLabel.append(themeButton);
panel.append(intro,languageLabel,themeLabel);
const wallpaperLabel=document.createElement('label');wallpaperLabel.textContent=t('wallpaper');
const wallpaperInput=document.createElement('input');wallpaperInput.type='file';wallpaperInput.accept='image/*';wallpaperInput.addEventListener('change',()=>saveBrandImage(wallpaperInput.files[0],brandingKeys.wallpaper));wallpaperLabel.append(wallpaperInput);
const logoTextLabel=document.createElement('label');logoTextLabel.textContent=t('logoText');
const logoTextInput=document.createElement('input');logoTextInput.type='text';logoTextInput.maxLength=4;logoTextInput.value=readBranding(brandingKeys.logoText)||'R';logoTextInput.addEventListener('input',()=>{try{localStorage.setItem(brandingKeys.logoText,logoTextInput.value);localStorage.removeItem(brandingKeys.logoImage)}catch{}applyBranding()});logoTextLabel.append(logoTextInput);
const logoImageLabel=document.createElement('label');logoImageLabel.textContent=t('logoImage');
const logoImageInput=document.createElement('input');logoImageInput.type='file';logoImageInput.accept='image/*';logoImageInput.addEventListener('change',()=>saveBrandImage(logoImageInput.files[0],brandingKeys.logoImage));logoImageLabel.append(logoImageInput);
const resetButton=document.createElement('button');resetButton.className='theme-toggle';resetButton.type='button';resetButton.textContent=t('resetBranding');resetButton.addEventListener('click',()=>{try{Object.values(brandingKeys).forEach(key=>localStorage.removeItem(key))}catch{}light=false;document.documentElement.dataset.theme='dark';themeButton.textContent=t('dark');applyBranding();logoTextInput.value='R';wallpaperInput.value='';logoImageInput.value='';accentSelect.value='#ed102e';iconRange.value='1';notify(t('saveSuccess'))});
const accentLabel=document.createElement('label');accentLabel.textContent=t('accentColor');
const accentSelect=document.createElement('select');
[['#ed102e','Redro Red'],['#d97706','Amber'],['#16a34a','Green'],['#7c3aed','Violet'],['#0891b2','Cyan']].forEach(([value,label])=>{const option=document.createElement('option');option.value=value;option.textContent=label;option.selected=(readBranding(brandingKeys.accent)||'#ed102e')===value;accentSelect.append(option)});
accentSelect.addEventListener('change',()=>{try{localStorage.setItem(brandingKeys.accent,accentSelect.value)}catch{}applyBranding()});accentLabel.append(accentSelect);
const iconLabel=document.createElement('label');iconLabel.textContent=t('iconSize');
const iconRange=document.createElement('input');iconRange.type='range';iconRange.min='.8';iconRange.max='1.25';iconRange.step='.05';iconRange.value=readBranding(brandingKeys.iconScale)||'1';
iconRange.addEventListener('input',()=>{try{localStorage.setItem(brandingKeys.iconScale,iconRange.value)}catch{}applyBranding()});iconLabel.append(iconRange);
panel.append(wallpaperLabel,logoTextLabel,logoImageLabel,resetButton);
panel.append(accentLabel,iconLabel);
const profileHeading=document.createElement('h3');profileHeading.textContent=t('profiles');
const profileNameInput=document.createElement('input');profileNameInput.type='text';profileNameInput.maxLength=24;profileNameInput.placeholder=t('profileName');
const profileSelect=document.createElement('select');profileSelect.setAttribute('aria-label',t('profiles'));
const refreshProfiles=()=>{profileSelect.replaceChildren();readThemeProfiles().forEach(profile=>{const option=document.createElement('option');option.value=profile.name;option.textContent=profile.name;profileSelect.append(option)})};
refreshProfiles();
const saveProfileButton=document.createElement('button');saveProfileButton.type='button';saveProfileButton.className='theme-toggle';saveProfileButton.textContent=t('saveProfile');saveProfileButton.addEventListener('click',()=>{if(saveThemeProfile(profileNameInput.value)){refreshProfiles();profileSelect.value=profileNameInput.value.trim().slice(0,24);profileNameInput.value='';notify(t('profileSaved'))}});
const applyProfileButton=document.createElement('button');applyProfileButton.type='button';applyProfileButton.className='theme-toggle';applyProfileButton.textContent=t('applyProfile');applyProfileButton.addEventListener('click',()=>{const profile=readThemeProfiles().find(item=>item.name===profileSelect.value);if(profile){applyThemeProfile(profile);accentSelect.value=profile.settings.accent||'#ed102e';iconRange.value=profile.settings.iconScale||'1';logoTextInput.value=profile.settings.logoText||'R';themeButton.textContent=light?t('light'):t('dark')}});
const deleteProfileButton=document.createElement('button');deleteProfileButton.type='button';deleteProfileButton.className='theme-toggle';deleteProfileButton.textContent=t('deleteProfile');deleteProfileButton.addEventListener('click',()=>{const profiles=readThemeProfiles().filter(item=>item.name!==profileSelect.value);try{localStorage.setItem(profileStorageKey,JSON.stringify(profiles));refreshProfiles();notify(t('profileDeleted'))}catch{notify(t('saveFailed'))}});
const profileActions=document.createElement('div');profileActions.className='profile-actions';profileActions.append(saveProfileButton,applyProfileButton,deleteProfileButton);
panel.append(profileHeading,profileNameInput,profileSelect,profileActions);
body.append(panel);
}
const controls=win.querySelectorAll('.window-title button');
const [minimize,maximize,close]=controls;
minimize.addEventListener('click',()=>{win.dataset.minimized='true';win.hidden=true;renderRunningApps()});
maximize.addEventListener('click',()=>win.classList.toggle('maximized'));
close.addEventListener('click',()=>redroClose(name));
win.addEventListener('pointerdown',()=>redroFocus(name));
const bar=win.querySelector('.window-title');
let drag=null;
bar.addEventListener('pointerdown',event=>{
if(event.button!==0||event.target.closest('button')||win.classList.contains('maximized'))return;
const rect=win.getBoundingClientRect();
const area=redroWorkspace.getBoundingClientRect();
drag={x:event.clientX,y:event.clientY,left:rect.left-area.left,top:rect.top-area.top};
bar.setPointerCapture(event.pointerId);
});
bar.addEventListener('pointermove',event=>{
if(!drag)return;
const area=redroWorkspace.getBoundingClientRect();
win.style.left=Math.max(0,Math.min(drag.left+event.clientX-(drag.x),area.width-win.offsetWidth))+'px';
win.style.top=Math.max(0,Math.min(drag.top+event.clientY-(drag.y),area.height-60))+'px';
win.style.right='auto';win.style.bottom='auto';
});
bar.addEventListener('pointerup',()=>drag=null);
bar.addEventListener('pointercancel',()=>drag=null);
let resize=win.querySelector('.window-resize-handle');
if(!resize){resize=document.createElement('div');resize.className='window-resize-handle';resize.setAttribute('aria-label','Resize window');win.append(resize)}
let sizing=null;
resize.addEventListener('pointerdown',event=>{
event.preventDefault();
const rect=win.getBoundingClientRect();
sizing={x:event.clientX,y:event.clientY,width:rect.width,height:rect.height};
resize.setPointerCapture(event.pointerId);
});
resize.addEventListener('pointermove',event=>{
if(!sizing)return;
const area=redroWorkspace.getBoundingClientRect();
win.style.width=Math.max(300,Math.min(sizing.width+event.clientX-sizing.x,area.width-parseFloat(win.style.left||0)))+'px';
win.style.height=Math.max(210,Math.min(sizing.height+event.clientY-sizing.y,area.height-parseFloat(win.style.top||0)))+'px';
});
resize.addEventListener('pointerup',()=>sizing=null);
resize.addEventListener('pointercancel',()=>sizing=null);
}
function redroCreateWindow(name){
const win=redroTemplate.cloneNode(true);
win.dataset.workspace=String(redroCurrentWorkspace);
win.hidden=false;
win.style.zIndex=String(++redroZ);
win.style.left=(28+redroWindows.size*24)+'px';
win.style.top=(30+redroWindows.size*20)+'px';
win.style.right='auto';win.style.bottom='auto';
win.classList.remove('maximized');
redroWorkspace.append(win);
redroBindWindow(win,name);
redroWindows.set(name,win);
runningApps.set(name,true);
return win;
}
function openApp(name){
if(name==='trash')name='files';
if(['power','lock','restart','shutdown'].includes(name)){
const key={power:'powerMessage',lock:'lockMessage',restart:'restartMessage',shutdown:'shutdownMessage'}[name];
notify(t(key));return;
}
if(!appData[name]&&name!=='settings')return;
if(!redroWindows.has(name))redroCreateWindow(name);
redroFocus(name);
showLauncher(false);
}
function renderRunningApps(){
const host=document.getElementById('runningApps');
host.replaceChildren();
redroWindows.forEach((win,name)=>{
const button=document.createElement('button');
button.type='button';
button.className='running-app'+(name===redroActive&&!win.hidden?' active':'');
button.textContent=redroLabel(name);
button.title=redroLabel(name);
button.setAttribute('aria-label',redroLabel(name));
button.addEventListener('click',()=>{
if(name===redroActive&&!win.hidden){win.dataset.minimized='true';win.hidden=true;renderRunningApps()}
else redroFocus(name);
});
host.append(button);
});
}
const firstWindow=document.getElementById('appWindow');
firstWindow.replaceWith(redroTemplate.cloneNode(true));
const initialWindow=redroWorkspace.querySelector('.app-window');
initialWindow.dataset.workspace='1';
initialWindow.hidden=false;
redroBindWindow(initialWindow,'files');
redroWindows.set('files',initialWindow);
redroActive='files';
activeApp='files';
renderRunningApps();

document.addEventListener('keydown',event=>{
if((event.ctrlKey||event.metaKey)&&event.altKey&&event.key==='ArrowRight'){event.preventDefault();redroSwitchWorkspace(redroCurrentWorkspace===2?1:2)}
if((event.ctrlKey||event.metaKey)&&event.altKey&&event.key==='ArrowLeft'){event.preventDefault();redroSwitchWorkspace(redroCurrentWorkspace===1?2:1)}
if(event.key==='Escape'&&redroActive){
const win=redroWindows.get(redroActive);
if(win){win.dataset.minimized='true';win.hidden=true;renderRunningApps()}
}
});
