const launcher=document.getElementById('launcher');
const search=document.getElementById('search');
const apps=document.getElementById('apps');
const toast=document.getElementById('toast');
const sessionOverlay=document.getElementById('sessionOverlay');
const sessionMessage=document.getElementById('sessionMessage');
let sessionKey='';
const launcherManager=window.RedroLauncher.create({launcher,search,apps,onOpen:(name,desktopId)=>desktopId?launchNativeApp(desktopId):openApp(name)});
const translations={
en:{thisPc:'This PC',trash:'Recycle Bin',home:'Home',store:'Redro Store',motto:'Lightweight • Powerful • Yours',demoStats:'Illustrative preview values',user:'Redro User',welcome:'Welcome back!',search:'Search applications...',allApps:'All Apps',internet:'Internet',multimedia:'Multimedia',graphics:'Graphics',productivity:'Productivity',systemTools:'System Tools',settings:'Settings',power:'Power',appsGames:'Apps & Games',webBrowser:'Web Browser',files:'Files',fileManager:'File Manager',terminal:'Terminal',commandLine:'Command Line',systemSettings:'System Settings',officeSuite:'Office Suite',imageViewer:'Image Viewer',viewPictures:'View Pictures',assistant:'Smart Assistant',lock:'Lock',restart:'Restart',shutdown:'Shut Down',desktop:'Desktop',documents:'Documents',downloads:'Downloads',music:'Music',pictures:'Pictures',videos:'Videos',sixItems:'6 items',settingsTitle:'Desktop Settings',settingsDescription:'Personalize your Redro desktop.',language:'Interface language',appearance:'Appearance',dark:'Dark mode',light:'Light mode',filesTitle:'Home',filesDescription:'This is a visual file manager preview. Real filesystem access will be connected through the native system bridge.',storeTitle:'Redro Store',storeDescription:'Your application library will appear here when the package and update system is ready.',terminalTitle:'Terminal',terminalDescription:'The terminal is not connected in this preview. Redro will use a separately permissioned native terminal application.',browserTitle:'Firefox',browserDescription:'The browser application will be launched by the native desktop host when integration is implemented.',officeTitle:'LibreOffice',officeDescription:'Office applications will be launched as native Linux applications.',imagesTitle:'Image Viewer',imagesDescription:'The image viewer is a visual preview in this build.',aiTitle:'Redro AI',aiDescription:'Redro AI is optional and will not run as an always-on background service.',powerMessage:'Power controls are not connected in this preview.',lockMessage:'Screen locking will be connected to the Linux session.',restartMessage:'Restart is not connected in this preview.',shutdownMessage:'Shut down is not connected in this preview.',languageChanged:'Language updated',workspaceMessage:'Workspace switching is a visual preview.',workspaceOne:'Workspace 1',workspaceTwo:'Workspace 2',workspaceSwitched:'Switched to workspace ',wallpaper:'Desktop wallpaper',logoText:'Logo text',logoImage:'Logo image',resetBranding:'Reset desktop appearance',accentColor:'Accent color',iconSize:'Desktop icon size',profiles:'Saved themes',profileName:'Theme name',saveProfile:'Save current theme',applyProfile:'Apply selected theme',deleteProfile:'Delete selected theme',profileNameRequired:'Enter a theme name first.',profileApplied:'Theme applied.',profileSaved:'Theme saved.',profileDeleted:'Theme deleted.',profileLimit:'You can save up to 12 themes.',saveFailed:'Could not save this image. Try a smaller file.',saveSuccess:'Customization saved locally.',invalidImage:'Choose a valid image file.',sessionTitle:'Redro session preview',sessionDescription:'This action is visual only in the browser prototype.',closePreview:'Close preview',wallpaperPreset:'Wallpaper style',wallpaperDefault:'Redro Eclipse',wallpaperCitadel:'Midnight Citadel',wallpaperEmber:'Ember Mist',wallpaperNone:'Use default desktop background',wallpaperApplied:'Wallpaper updated'},
ar:{thisPc:'هذا الكمبيوتر',trash:'سلة المحذوفات',home:'الرئيسية',store:'متجر ريدرو',motto:'خفيف • قوي • ملكك',demoStats:'قيم توضيحية للمعاينة',user:'مستخدم ريدرو',welcome:'أهلاً بعودتك!',search:'ابحث عن التطبيقات...',allApps:'كل التطبيقات',internet:'الإنترنت',multimedia:'الوسائط',graphics:'الرسوميات',productivity:'الإنتاجية',systemTools:'أدوات النظام',settings:'الإعدادات',power:'الطاقة',appsGames:'تطبيقات وألعاب',webBrowser:'متصفح ويب',files:'الملفات',fileManager:'مدير الملفات',terminal:'الطرفية',commandLine:'سطر الأوامر',systemSettings:'إعدادات النظام',officeSuite:'حزمة مكتبية',imageViewer:'عارض الصور',viewPictures:'عرض الصور',assistant:'مساعد ذكي',lock:'قفل',restart:'إعادة التشغيل',shutdown:'إيقاف التشغيل',desktop:'سطح المكتب',documents:'المستندات',downloads:'التنزيلات',music:'الموسيقى',pictures:'الصور',videos:'الفيديوهات',sixItems:'6 عناصر',settingsTitle:'إعدادات سطح المكتب',settingsDescription:'خصص سطح مكتب ريدرو كما تحب.',language:'لغة الواجهة',appearance:'المظهر',dark:'الوضع الداكن',light:'الوضع الفاتح',filesTitle:'الرئيسية',filesDescription:'هذه معاينة مرئية لمدير الملفات. سيتم ربط ملفات النظام عبر الجسر الأصلي لاحقاً.',storeTitle:'متجر ريدرو',storeDescription:'ستظهر مكتبة التطبيقات عند اكتمال نظام الحزم والتحديثات.',terminalTitle:'الطرفية',terminalDescription:'الطرفية غير متصلة في هذه المعاينة. سيتم تشغيل تطبيق طرفية أصلي بصلاحيات منفصلة.',browserTitle:'فايرفوكس',browserDescription:'سيتم تشغيل المتصفح كتطبيق Linux أصلي عند تنفيذ الربط.',officeTitle:'LibreOffice',officeDescription:'سيتم تشغيل التطبيقات المكتبية كتطبيقات Linux أصلية.',imagesTitle:'عارض الصور',imagesDescription:'عارض الصور هنا مجرد معاينة مرئية.',aiTitle:'ريدرو AI',aiDescription:'الذكاء الاصطناعي اختياري ولن يعمل كخدمة دائمة في الخلفية.',powerMessage:'أدوات الطاقة غير متصلة في هذه المعاينة.',lockMessage:'سيتم ربط قفل الشاشة بجلسة Linux.',restartMessage:'إعادة التشغيل غير متصلة في هذه المعاينة.',shutdownMessage:'إيقاف التشغيل غير متصل في هذه المعاينة.',languageChanged:'تم تحديث اللغة',workspaceMessage:'تبديل مساحات العمل مجرد معاينة مرئية.',workspaceOne:'مساحة العمل 1',workspaceTwo:'مساحة العمل 2',workspaceSwitched:'تم الانتقال إلى مساحة العمل ',wallpaper:'خلفية سطح المكتب',logoText:'نص الشعار',logoImage:'صورة الشعار',resetBranding:'إعادة ضبط مظهر سطح المكتب',accentColor:'لون التمييز',iconSize:'حجم أيقونات سطح المكتب',profiles:'المظاهر المحفوظة',profileName:'اسم المظهر',saveProfile:'حفظ المظهر الحالي',applyProfile:'تطبيق المظهر المحدد',deleteProfile:'حذف المظهر المحدد',profileNameRequired:'أدخل اسم المظهر أولاً.',profileApplied:'تم تطبيق المظهر.',profileSaved:'تم حفظ المظهر.',profileDeleted:'تم حذف المظهر.',profileLimit:'يمكنك حفظ 12 مظهراً كحد أقصى.',saveFailed:'تعذر حفظ الصورة. جرّب ملفاً أصغر.',saveSuccess:'تم حفظ التخصيص محلياً.',invalidImage:'اختر ملف صورة صالحاً.',sessionTitle:'معاينة جلسة ريدرو',sessionDescription:'هذا الإجراء مرئي فقط داخل نموذج المتصفح.',closePreview:'إغلاق المعاينة',wallpaperPreset:'نمط الخلفية',wallpaperDefault:'كسوف ريدرو',wallpaperCitadel:'قلعة منتصف الليل',wallpaperEmber:'ضباب الجمر',wallpaperNone:'استخدم خلفية سطح المكتب الافتراضية',wallpaperApplied:'تم تحديث الخلفية'}
};
const readPreference=key=>{try{return window.localStorage.getItem(key)||''}catch{return ''}};
const writePreference=(key,value)=>{try{if(value)window.localStorage.setItem(key,value);else window.localStorage.removeItem(key)}catch{}};
let language=readPreference('redro-language')==='ar'?'ar':'en';
let light=readPreference('redro-light-mode')==='true';
const runningApps=new Map();
let activeApp='files';
const appData={files:['filesTitle','filesDescription'],store:['storeTitle','storeDescription'],terminal:['terminalTitle','terminalDescription'],browser:['browserTitle','browserDescription'],office:['officeTitle','officeDescription'],images:['imagesTitle','imagesDescription'],ai:['aiTitle','aiDescription']};
const appearance=window.RedroAppearance;
const brandingKeys=appearance.keys;
const readBranding=appearance.read;
const readThemeProfiles=appearance.profiles;
function saveThemeProfile(name){const result=appearance.saveProfile(name,light);if(!result.ok)notify(t(result.reason==='name'?'profileNameRequired':result.reason==='limit'?'profileLimit':'saveFailed'));return result.ok}
function applyThemeProfile(profile){const nextLight=appearance.applyProfile(profile);if(nextLight===false&&profile.settings.light!==false){notify(t('saveFailed'));return}light=nextLight;document.documentElement.dataset.theme=light?'light':'dark';notify(t('profileApplied'))}
function applyBranding(){appearance.apply()}
function saveBrandImage(file,key){if(!file)return;if(!file.type.startsWith('image/')){notify(t('invalidImage'));return}if(file.size>2500000){notify(t('saveFailed'));return}const reader=new FileReader();reader.onload=()=>{if(appearance.write(key,reader.result)){if(key===brandingKeys.wallpaper)appearance.write(brandingKeys.wallpaperPreset,'');applyBranding();notify(t('saveSuccess'))}else notify(t('saveFailed'))};reader.onerror=()=>notify(t('saveFailed'));reader.readAsDataURL(file)}
function launchNativeApp(desktopId){
if(!window.RedroBridge?.isAvailable()){
notify(language==='ar'?'الجسر الأصلي غير متصل حالياً':'Native system bridge is not connected yet');
return;
}
window.RedroBridge.launchApp(desktopId).then(()=>notify(language==='ar'?'تم إرسال طلب التشغيل':'Launch request sent')).catch(()=>notify(language==='ar'?'تعذر تشغيل التطبيق':'Could not launch this application'));
}
function loadNativeApplications(){
if(!window.RedroBridge?.isAvailable())return;
window.RedroBridge.listApps().then(result=>{
if(result&&Array.isArray(result.apps))launcherManager.setNativeApps(result.apps);
}).catch(()=>{});
}
function formatSystemBytes(value){
const bytes=Number(value);
if(!Number.isFinite(bytes)||bytes<=0)return '—';
const units=['B','KB','MB','GB','TB'];
const index=Math.min(Math.floor(Math.log(bytes)/Math.log(1024)),units.length-1);
return (bytes/Math.pow(1024,index)).toFixed(index===0?0:1)+' '+units[index];
}
function loadNativeSystemStatus(){
if(!window.RedroBridge?.isAvailable()||loadNativeSystemStatus.pending)return;
loadNativeSystemStatus.pending=true;
window.RedroBridge.getStatus().then(result=>{
if(!result||typeof result!=='object')return;
const cpu=Number(result.cpuUsagePercent);
if(Number.isFinite(cpu)&&cpu>=0&&cpu<=100){
document.getElementById('cpuValue').textContent=Math.round(cpu)+'%';
document.getElementById('cpuMeter').style.width=Math.round(cpu)+'%';
}
const total=Number(result.memoryTotalBytes);
const available=Number(result.memoryAvailableBytes);
if(Number.isFinite(total)&&total>0&&Number.isFinite(available)){
const used=Math.max(0,Math.min(total,total-available));
document.getElementById('ramValue').textContent=formatSystemBytes(used)+' / '+formatSystemBytes(total);
document.getElementById('ramMeter').style.width=Math.round(used/total*100)+'%';
}
const diskTotal=Number(result.diskTotalBytes);
const diskAvailable=Number(result.diskAvailableBytes);
if(Number.isFinite(diskTotal)&&diskTotal>0&&Number.isFinite(diskAvailable)){
const diskUsed=Math.max(0,Math.min(diskTotal,diskTotal-diskAvailable));
document.getElementById('diskValue').textContent=formatSystemBytes(diskUsed)+' / '+formatSystemBytes(diskTotal);
document.getElementById('diskMeter').style.width=Math.round(diskUsed/diskTotal*100)+'%';
}
const details=[result.kernelRelease,result.hostname].filter(Boolean).join(' · ');
if(details)document.getElementById('systemInfo').textContent=details;
}).catch(()=>{}).finally(()=>{loadNativeSystemStatus.pending=false;});
}
function t(key){return translations[language][key]||key}
function notify(message){toast.textContent=message;toast.hidden=false;window.clearTimeout(notify.timer);notify.timer=window.setTimeout(()=>toast.hidden=true,2600)}
function showSession(key){sessionKey=key;sessionMessage.textContent=t(key);sessionOverlay.hidden=false;launcherManager.show(false);document.getElementById('sessionDismiss').focus()}
function closeSession(){sessionKey='';sessionOverlay.hidden=true}
function translate(){
document.getElementById('languageButton').textContent=language==='en'?'عربي':'English';
document.documentElement.lang=language;
document.documentElement.dir=language==='ar'?'rtl':'ltr';
document.querySelectorAll('[data-i18n]:not(label):not(h3)').forEach(node=>{node.textContent=t(node.dataset.i18n)});
document.querySelectorAll('label[data-i18n],h3[data-i18n]').forEach(node=>{const textNode=[...node.childNodes].find(child=>child.nodeType===Node.TEXT_NODE);if(textNode)textNode.nodeValue=t(node.dataset.i18n)});
document.querySelectorAll('option[data-i18n]').forEach(node=>{node.textContent=t(node.dataset.i18n)});
document.querySelectorAll('[data-i18n-placeholder]').forEach(node=>{node.placeholder=t(node.dataset.i18nPlaceholder)});
document.querySelectorAll('.file-grid small,.file-sidebar button span').forEach(node=>{const key=node.dataset.key;if(key)node.textContent=t(key)});
if(sessionKey)sessionMessage.textContent=t(sessionKey);
launcherManager.filter();
}
document.getElementById('powerButton').addEventListener('click',()=>showSession('powerMessage'));
document.getElementById('sessionDismiss').addEventListener('click',closeSession);
sessionOverlay.addEventListener('click',event=>{if(event.target===sessionOverlay)closeSession()});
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
document.getElementById('languageButton')?.addEventListener('click',()=>{language=language==='en'?'ar':'en';writePreference('redro-language',language);translate();updateClock();notify(t('languageChanged'))});
const redroWorkspace=document.querySelector('.workspace');
const redroTemplate=document.getElementById('appWindow').cloneNode(true);
const redroWindows=new Map();
let redroActive='files';
let redroZ=20;
const workspaceManager=window.RedroWorkspaceManager.create({getWindows:()=>redroWindows,setActive:name=>{redroActive=name;activeApp=name},nextZ:()=>++redroZ,render:()=>renderRunningApps(),translate:key=>t(key)});
workspaceManager.bindButtons(document.querySelectorAll('.workspace-switch'));
function redroSwitchWorkspace(id){workspaceManager.switchTo(id)}
function redroLabel(name){return appLabel(name)}
function redroFocus(name){
const win=redroWindows.get(name);
if(!win)return;
const workspace=Number(win.dataset.workspace||1);
if(workspace!==workspaceManager.current())redroSwitchWorkspace(workspace);
redroWindows.forEach((item,key)=>{item.style.zIndex=key===name?String(++redroZ):item.style.zIndex});
win.dataset.minimized='false';
win.hidden=false;
redroActive=name;
activeApp=name;
renderRunningApps();
}
function redroMinimize(name){
const win=redroWindows.get(name);
if(!win)return;
win.dataset.minimized='true';
win.hidden=true;
redroActivateTopWindow();
}
function redroActivateTopWindow(){
const next=[...redroWindows.entries()].filter(([name,win])=>Number(win.dataset.workspace||1)===workspaceManager.current()&&win.dataset.minimized!=='true'&&!win.hidden).sort((a,b)=>(Number(b[1].style.zIndex)||0)-(Number(a[1].style.zIndex)||0))[0];
if(next)redroFocus(next[0]);
else{redroActive='';activeApp='';renderRunningApps()}
}
function redroClose(name){
const win=redroWindows.get(name);
if(!win)return;
win.remove();
redroWindows.delete(name);
runningApps.delete(name);
redroActivateTopWindow();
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
languageLabel.dataset.i18n='language';
languageLabel.textContent=t('language');
const languageSelect=document.createElement('select');
[['en','English'],['ar','العربية']].forEach(([value,label])=>{const option=document.createElement('option');option.value=value;option.textContent=label;option.selected=language===value;languageSelect.append(option)});
languageSelect.addEventListener('change',event=>{language=event.target.value;writePreference('redro-language',language);translate();languageSelect.value=language;notify(t('languageChanged'))});
languageLabel.append(languageSelect);
const themeLabel=document.createElement('label');
themeLabel.dataset.i18n='appearance';
themeLabel.textContent=t('appearance');
const themeButton=document.createElement('button');
themeButton.className='theme-toggle';
themeButton.textContent=light?t('light'):t('dark');
themeButton.addEventListener('click',()=>{light=!light;writePreference('redro-light-mode',String(light));document.documentElement.dataset.theme=light?'light':'dark';themeButton.textContent=light?t('light'):t('dark')});
themeLabel.append(themeButton);
panel.append(intro,languageLabel,themeLabel);
const wallpaperLabel=document.createElement('label');wallpaperLabel.dataset.i18n='wallpaper';wallpaperLabel.textContent=t('wallpaper');
const wallpaperInput=document.createElement('input');wallpaperInput.type='file';wallpaperInput.accept='image/*';wallpaperInput.addEventListener('change',()=>{saveBrandImage(wallpaperInput.files[0],brandingKeys.wallpaper);presetSelect.value='none';syncPresetButtons()});wallpaperLabel.append(wallpaperInput);
const presetLabel=document.createElement('label');presetLabel.dataset.i18n='wallpaperPreset';presetLabel.textContent=t('wallpaperPreset');
const presetSelect=document.createElement('select');
[['none','wallpaperNone'],['eclipse','wallpaperDefault'],['citadel','wallpaperCitadel'],['ember','wallpaperEmber']].forEach(([value,labelKey])=>{const option=document.createElement('option');option.value=value;option.dataset.i18n=labelKey;option.textContent=t(labelKey);option.selected=(value==='none'&&!appearance.read(brandingKeys.wallpaperPreset)&&!appearance.read(brandingKeys.wallpaper))||appearance.read(brandingKeys.wallpaperPreset)===value;presetSelect.append(option)});
const presetButtons=document.createElement('div');presetButtons.className='wallpaper-presets';presetButtons.setAttribute('role','group');presetButtons.setAttribute('aria-label',t('wallpaperPreset'));
const presetLabels={eclipse:'wallpaperDefault',citadel:'wallpaperCitadel',ember:'wallpaperEmber'};
const syncPresetButtons=()=>presetButtons.querySelectorAll('button').forEach(button=>button.classList.toggle('active',button.dataset.preset===appearance.read(brandingKeys.wallpaperPreset)));
Object.keys(appearance.wallpaperPresets).forEach(preset=>{const labelKey=presetLabels[preset];const button=document.createElement('button');button.type='button';button.className='wallpaper-preset';button.dataset.preset=preset;button.dataset.i18n=labelKey;button.textContent=t(labelKey);button.style.backgroundImage=appearance.wallpaperPresets[preset];button.addEventListener('click',()=>{presetSelect.value=preset;presetSelect.dispatchEvent(new Event('change'))});presetButtons.append(button)});
presetSelect.addEventListener('change',()=>{appearance.write(brandingKeys.wallpaper,'');appearance.write(brandingKeys.wallpaperPreset,presetSelect.value==='none'?'':presetSelect.value);applyBranding();syncPresetButtons();notify(t('wallpaperApplied'))});
presetLabel.append(presetSelect);
syncPresetButtons();
const logoTextLabel=document.createElement('label');logoTextLabel.dataset.i18n='logoText';logoTextLabel.textContent=t('logoText');
const logoTextInput=document.createElement('input');logoTextInput.type='text';logoTextInput.maxLength=4;logoTextInput.value=readBranding(brandingKeys.logoText)||'R';logoTextInput.addEventListener('input',()=>{appearance.write(brandingKeys.logoText,logoTextInput.value);appearance.write(brandingKeys.logoImage,'');applyBranding()});logoTextLabel.append(logoTextInput);
const logoImageLabel=document.createElement('label');logoImageLabel.dataset.i18n='logoImage';logoImageLabel.textContent=t('logoImage');
const logoImageInput=document.createElement('input');logoImageInput.type='file';logoImageInput.accept='image/*';logoImageInput.addEventListener('change',()=>saveBrandImage(logoImageInput.files[0],brandingKeys.logoImage));logoImageLabel.append(logoImageInput);
const resetButton=document.createElement('button');resetButton.className='theme-toggle';resetButton.type='button';resetButton.dataset.i18n='resetBranding';resetButton.textContent=t('resetBranding');resetButton.addEventListener('click',()=>{appearance.reset();light=false;writePreference('redro-light-mode','false');document.documentElement.dataset.theme='dark';themeButton.textContent=t('dark');applyBranding();logoTextInput.value='R';wallpaperInput.value='';logoImageInput.value='';presetSelect.value='none';accentSelect.value='#ed102e';iconRange.value='1';notify(t('saveSuccess'))});
const accentLabel=document.createElement('label');accentLabel.dataset.i18n='accentColor';accentLabel.textContent=t('accentColor');
const accentSelect=document.createElement('select');
[['#ed102e','Redro Red'],['#d97706','Amber'],['#16a34a','Green'],['#7c3aed','Violet'],['#0891b2','Cyan']].forEach(([value,label])=>{const option=document.createElement('option');option.value=value;option.textContent=label;option.selected=(readBranding(brandingKeys.accent)||'#ed102e')===value;accentSelect.append(option)});
accentSelect.addEventListener('change',()=>{appearance.write(brandingKeys.accent,accentSelect.value);applyBranding()});accentLabel.append(accentSelect);
const iconLabel=document.createElement('label');iconLabel.dataset.i18n='iconSize';iconLabel.textContent=t('iconSize');
const iconRange=document.createElement('input');iconRange.type='range';iconRange.min='.8';iconRange.max='1.25';iconRange.step='.05';iconRange.value=readBranding(brandingKeys.iconScale)||'1';
iconRange.addEventListener('input',()=>{appearance.write(brandingKeys.iconScale,iconRange.value);applyBranding()});iconLabel.append(iconRange);
panel.append(wallpaperLabel,presetLabel,presetButtons,logoTextLabel,logoImageLabel,resetButton);
panel.append(accentLabel,iconLabel);
const profileHeading=document.createElement('h3');profileHeading.dataset.i18n='profiles';profileHeading.textContent=t('profiles');
const profileNameInput=document.createElement('input');profileNameInput.type='text';profileNameInput.maxLength=24;profileNameInput.placeholder=t('profileName');
const profileSelect=document.createElement('select');profileSelect.setAttribute('aria-label',t('profiles'));
const refreshProfiles=()=>{profileSelect.replaceChildren();readThemeProfiles().forEach(profile=>{const option=document.createElement('option');option.value=profile.name;option.textContent=profile.name;profileSelect.append(option)})};
refreshProfiles();
const saveProfileButton=document.createElement('button');saveProfileButton.type='button';saveProfileButton.className='theme-toggle';saveProfileButton.textContent=t('saveProfile');saveProfileButton.addEventListener('click',()=>{if(saveThemeProfile(profileNameInput.value)){refreshProfiles();profileSelect.value=profileNameInput.value.trim().slice(0,24);profileNameInput.value='';notify(t('profileSaved'))}});
const applyProfileButton=document.createElement('button');applyProfileButton.type='button';applyProfileButton.className='theme-toggle';applyProfileButton.textContent=t('applyProfile');applyProfileButton.addEventListener('click',()=>{const profile=readThemeProfiles().find(item=>item.name===profileSelect.value);if(profile){applyThemeProfile(profile);accentSelect.value=profile.settings.accent||'#ed102e';iconRange.value=profile.settings.iconScale||'1';logoTextInput.value=profile.settings.logoText||'R';themeButton.textContent=light?t('light'):t('dark')}});
const deleteProfileButton=document.createElement('button');deleteProfileButton.type='button';deleteProfileButton.className='theme-toggle';deleteProfileButton.textContent=t('deleteProfile');deleteProfileButton.addEventListener('click',()=>{if(appearance.removeProfile(profileSelect.value)){refreshProfiles();notify(t('profileDeleted'))}else notify(t('saveFailed'))});
const profileActions=document.createElement('div');profileActions.className='profile-actions';profileActions.append(saveProfileButton,applyProfileButton,deleteProfileButton);
panel.append(profileHeading,profileNameInput,profileSelect,profileActions);
body.append(panel);
}
const controls=win.querySelectorAll('.window-title button');
const [minimize,maximize,close]=controls;
minimize.addEventListener('click',()=>redroMinimize(name));
close.addEventListener('click',()=>redroClose(name));
win.addEventListener('pointerdown',()=>redroFocus(name));
window.RedroWindowGeometry.attach(win,redroWorkspace);
if(name==='files'){
const sidebar=win.querySelector('.file-sidebar');
const grid=win.querySelector('.file-grid');
const locationInput=win.querySelector('.window-toolbar input');
const selectLocation=label=>{sidebar.querySelectorAll('button').forEach(button=>button.classList.toggle('selected',button.textContent.trim().endsWith(label)));locationInput.value=label;};
sidebar.querySelectorAll('button').forEach(button=>button.addEventListener('click',()=>selectLocation(button.textContent.trim())));
grid.querySelectorAll('button').forEach(button=>button.addEventListener('dblclick',()=>selectLocation(button.textContent.trim())));
win.querySelector('.window-toolbar .home-tool').addEventListener('click',()=>selectLocation(t('home')));
}
}
function positionWindow(win,index){
const mobile=window.matchMedia('(max-width:700px)').matches;
const offset=mobile?Math.min(index*12,36):index*24;
if(mobile){
win.style.left=`${8+offset}px`;
win.style.top=`${8+offset}px`;
win.style.right=`${8+offset}px`;
win.style.bottom='auto';
win.style.width='auto';
}else{
win.style.left=`${28+offset}px`;
win.style.top=`${30+Math.min(index*20,80)}px`;
win.style.right='auto';
win.style.bottom='auto';
}
}
function redroCreateWindow(name){
const win=redroTemplate.cloneNode(true);
win.dataset.workspace=String(workspaceManager.current());
win.hidden=false;
win.style.zIndex=String(++redroZ);
positionWindow(win,redroWindows.size);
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
showSession(key);return;
}
if(!appData[name]&&name!=='settings')return;
if(!redroWindows.has(name))redroCreateWindow(name);
redroFocus(name);
launcherManager.show(false);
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
if(name===redroActive&&!win.hidden)redroMinimize(name);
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
loadNativeApplications();
loadNativeSystemStatus();
window.setInterval(loadNativeSystemStatus,5000);
appearance.apply();
document.documentElement.dataset.theme=light?'light':'dark';
translate();
updateClock();
window.setInterval(updateClock,30000);

document.addEventListener('keydown',event=>{
const key=event.key.toLowerCase();
if((event.ctrlKey||event.metaKey)&&key==='k'){
event.preventDefault();
launcherManager.show(true);
return;
}
if((event.ctrlKey||event.metaKey)&&event.altKey&&event.key==='ArrowRight'){event.preventDefault();redroSwitchWorkspace(workspaceManager.current()===2?1:2);return}
if((event.ctrlKey||event.metaKey)&&event.altKey&&event.key==='ArrowLeft'){event.preventDefault();redroSwitchWorkspace(workspaceManager.current()===1?2:1);return}
if(event.key==='Escape'){
if(!sessionOverlay.hidden){closeSession();return;}
if(!launcher.hidden){launcherManager.show(false);return;}
if(redroActive){
const win=redroWindows.get(redroActive);
if(win)redroMinimize(redroActive);
}
}
});
