const launcher=document.getElementById('launcher');
const appWindow=document.getElementById('appWindow');
const title=document.getElementById('appTitle');
const description=document.getElementById('appDescription');
const search=document.getElementById('search');
const translations={
en:{files:'Files',store:'Redro Store',settings:'Settings',terminal:'Terminal',preview:'DESKTOP PREVIEW',welcome:'Welcome to <b>Redro.</b>',tagline:'A focused workspace. Your system, your applications, your control.',openApps:'Open applications ↗',applications:'Applications',search:'Search applications',workspace:'Workspace 1',language:'عربي',filesTitle:'File manager',filesDescription:'The native file manager will be connected in a later milestone. This preview does not access your device files.',storeTitle:'Your application library',storeDescription:'The application catalog will be connected after package verification and update security are implemented.',terminalTitle:'Terminal is not connected',terminalDescription:'A secure native launch action will be designed separately. The desktop UI will not expose arbitrary shell execution.',settingsTitle:'Desktop settings',settingsDescription:'Choose the interface language and appearance.'},
ar:{files:'الملفات',store:'متجر ريدرو',settings:'الإعدادات',terminal:'الطرفية',preview:'معاينة سطح المكتب',welcome:'أهلاً بك في <b>ريدرو.</b>',tagline:'مساحة عمل بسيطة. نظامك وتطبيقاتك تحت سيطرتك.',openApps:'فتح التطبيقات ↗',applications:'التطبيقات',search:'ابحث عن تطبيق',workspace:'مساحة العمل 1',language:'English',filesTitle:'مدير الملفات',filesDescription:'سيتم ربط مدير الملفات الأصلي في مرحلة لاحقة. هذه المعاينة لا تصل إلى ملفات جهازك.',storeTitle:'مكتبة تطبيقاتك',storeDescription:'سيتم ربط متجر التطبيقات بعد تنفيذ التحقق من الحزم وتأمين التحديثات.',terminalTitle:'الطرفية غير متصلة',terminalDescription:'سيتم تصميم تشغيل أصلي وآمن بشكل منفصل. لن تسمح الواجهة بتنفيذ أوامر نظام عشوائية.',settingsTitle:'إعدادات سطح المكتب',settingsDescription:'اختر لغة الواجهة والمظهر.'}
};
let language='en';
let light=false;
const appData={
files:{title:'filesTitle',description:'filesDescription'},
store:{title:'storeTitle',description:'storeDescription'},
terminal:{title:'terminalTitle',description:'terminalDescription'}
};
function t(key){return translations[language][key]||key}
function translate(){
document.documentElement.lang=language;
document.documentElement.dir=language==='ar'?'rtl':'ltr';
document.querySelectorAll('[data-i18n]').forEach(node=>{const key=node.dataset.i18n;node.innerHTML=t(key)});
document.querySelectorAll('[data-i18n-placeholder]').forEach(node=>node.placeholder=t(node.dataset.i18nPlaceholder));
document.getElementById('workspaceLabel').textContent=t('workspace');
document.getElementById('languageButton').textContent=t('language');
if(!appWindow.hidden&&title.dataset.app==='settings')renderSettings();
}
function showLauncher(open){launcher.hidden=!open;if(open){search.value='';filterApps();search.focus()}}
function renderSettings(){
title.textContent=t('settingsTitle');
description.replaceChildren();
const intro=document.createElement('p');intro.textContent=t('settingsDescription');description.append(intro);
const controls=document.createElement('div');controls.className='settings-controls';
const languageLabel=document.createElement('label');languageLabel.textContent=language==='ar'?'لغة الواجهة':'Interface language';
const languageSelect=document.createElement('select');
[['en','English'],['ar','العربية']].forEach(([value,label])=>{const option=document.createElement('option');option.value=value;option.textContent=label;option.selected=language===value;languageSelect.append(option)});
languageSelect.addEventListener('change',event=>{language=event.target.value;translate()});
languageLabel.append(languageSelect);
const themeButton=document.createElement('button');themeButton.className='setting-action';themeButton.textContent=light?(language==='ar'?'تفعيل الوضع الداكن':'Enable dark mode'):(language==='ar'?'تفعيل الوضع الفاتح':'Enable light mode');
themeButton.addEventListener('click',()=>{light=!light;document.documentElement.dataset.theme=light?'light':'dark';renderSettings()});
controls.append(languageLabel,themeButton);description.append(controls);
}
function openApp(name){
if(name==='settings'){title.dataset.app='settings';renderSettings()}
else{const app=appData[name];if(!app)return;title.dataset.app=name;title.textContent=t(app.title);description.textContent=t(app.description)}
appWindow.hidden=false;showLauncher(false);
}
function filterApps(){const query=search.value.trim().toLowerCase();document.querySelectorAll('.apps button').forEach(item=>item.hidden=!item.textContent.toLowerCase().includes(query))}
document.getElementById('home').addEventListener('click',()=>showLauncher(launcher.hidden));
document.getElementById('dockHome').addEventListener('click',()=>showLauncher(launcher.hidden));
document.getElementById('open').addEventListener('click',()=>showLauncher(true));
document.getElementById('close').addEventListener('click',()=>showLauncher(false));
document.getElementById('closeApp').addEventListener('click',()=>appWindow.hidden=true);
document.getElementById('languageButton').addEventListener('click',()=>{language=language==='en'?'ar':'en';translate()});
search.addEventListener('input',filterApps);
document.querySelectorAll('[data-app]').forEach(item=>item.addEventListener('click',()=>openApp(item.dataset.app)));
function updateClock(){document.getElementById('clock').textContent=new Intl.DateTimeFormat(language==='ar'?'ar':'en',{hour:'2-digit',minute:'2-digit'}).format(new Date())}
updateClock();window.setInterval(updateClock,30000);
document.addEventListener('keydown',event=>{if(event.key==='Escape'){showLauncher(false);appWindow.hidden=true}if((event.ctrlKey||event.metaKey)&&event.key.toLowerCase()==='k'){event.preventDefault();showLauncher(true)}});
translate();