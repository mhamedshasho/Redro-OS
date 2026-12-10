(()=>{
const keys=Object.freeze({wallpaper:'redro-wallpaper',logoText:'redro-logo-text',logoImage:'redro-logo-image',accent:'redro-accent',iconScale:'redro-icon-scale'});
const profileKey='redro-theme-profiles';
const read=key=>{try{return localStorage.getItem(key)||''}catch{return ''}};
const write=(key,value)=>{try{if(value)localStorage.setItem(key,value);else localStorage.removeItem(key);return true}catch{return false}};
const profiles=()=>{try{const value=JSON.parse(localStorage.getItem(profileKey)||'[]');return Array.isArray(value)?value.filter(item=>item&&typeof item.name==='string'&&item.settings&&typeof item.settings==='object'):[]}catch{return []}};
const apply=()=>{
const accent=read(keys.accent)||'#ed102e';
const scale=Number(read(keys.iconScale)||'1');
document.documentElement.style.setProperty('--user-accent',/^#[0-9a-f]{6}$/i.test(accent)?accent:'#ed102e');
document.documentElement.style.setProperty('--desktop-icon-scale',String(Number.isFinite(scale)?Math.max(.8,Math.min(1.25,scale)):1));
const wallpaper=read(keys.wallpaper);
const logoText=read(keys.logoText)||'R';
const logoImage=read(keys.logoImage);
const workspace=document.querySelector('.workspace');
if(workspace){workspace.style.backgroundImage=wallpaper?'linear-gradient(#08070a55,#08070a55),url('+JSON.stringify(wallpaper)+')':'';workspace.style.backgroundSize=wallpaper?'cover':'';workspace.style.backgroundPosition='center'}
['.wallpaper-glow','.wallpaper-orb','.wallpaper-mountains','.wallpaper-castle'].forEach(selector=>{const node=document.querySelector(selector);if(node)node.hidden=!!wallpaper});
document.querySelectorAll('.hero-logo,.brand-mark,.profile-logo,.dock-logo').forEach(node=>{node.textContent=logoImage?'':logoText;node.style.backgroundImage=logoImage?'url('+JSON.stringify(logoImage)+')':'';node.style.backgroundSize='contain';node.style.backgroundPosition='center';node.style.backgroundRepeat='no-repeat';node.style.color=logoImage?'transparent':'';node.style.textShadow=logoImage?'none':''});
};
const capture=light=>{const settings={};Object.entries(keys).forEach(([name,key])=>settings[name]=read(key));settings.light=!!light;return settings};
const saveProfile=(name,light)=>{
const clean=String(name||'').trim().slice(0,24);
if(!clean)return {ok:false,reason:'name'};
const list=profiles();
const profile={name:clean,settings:capture(light)};
const index=list.findIndex(item=>item.name.toLocaleLowerCase()===clean.toLocaleLowerCase());
if(index>=0)list[index]=profile;
else if(list.length>=12)return {ok:false,reason:'limit'};
try{localStorage.setItem(profileKey,JSON.stringify(index>=0?list:[...list,profile]));return {ok:true}}catch{return {ok:false,reason:'storage'}};
};
const applyProfile=profile=>{
if(!profile||!profile.settings)return false;
try{Object.entries(keys).forEach(([name,key])=>{const value=profile.settings[name];if(value)localStorage.setItem(key,value);else localStorage.removeItem(key)});apply();return !!profile.settings.light}catch{return false}
};
const removeProfile=name=>{try{localStorage.setItem(profileKey,JSON.stringify(profiles().filter(item=>item.name!==name)));return true}catch{return false}};
const reset=()=>{Object.values(keys).forEach(key=>write(key,''));apply()};
window.RedroAppearance=Object.freeze({keys,read,write,profiles,apply,capture,saveProfile,applyProfile,removeProfile,reset});
})();
