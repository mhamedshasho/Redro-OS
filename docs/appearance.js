(()=>{
const keys=Object.freeze({wallpaper:'redro-wallpaper',wallpaperPreset:'redro-wallpaper-preset',logoText:'redro-logo-text',logoImage:'redro-logo-image',accent:'redro-accent',iconScale:'redro-icon-scale'});
const profileKey='redro-theme-profiles';
const svgWallpaper=svg=>`url(\"data:image/svg+xml,${encodeURIComponent(svg)}\")`;
const wallpaperPresets=Object.freeze({
  eclipse:'radial-gradient(circle at 54% 30%,#12070b 0 18%,transparent 42%),radial-gradient(ellipse at 50% 78%,#ed102b55,transparent 42%),linear-gradient(155deg,#08080c 0%,#350812 48%,#09090d 100%)',
  citadel:svgWallpaper('<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 1600 900\"><defs><linearGradient id=\"sky\" x2=\"0\" y2=\"1\"><stop stop-color=\"#08080d\"/><stop offset=\".55\" stop-color=\"#3a0815\"/><stop offset=\"1\" stop-color=\"#09080d\"/></linearGradient><radialGradient id=\"sun\"><stop stop-color=\"#ff5265\"/><stop offset=\".35\" stop-color=\"#ed102e\"/><stop offset=\".37\" stop-color=\"#260711\"/><stop offset=\"1\" stop-color=\"#260711\"/></radialGradient></defs><rect width=\"1600\" height=\"900\" fill=\"url(#sky)\"/><circle cx=\"1040\" cy=\"280\" r=\"235\" fill=\"url(#sun)\" opacity=\".95\"/><path fill=\"#130811\" d=\"M0 690 220 480 380 650 570 380 760 650 950 430 1120 650 1330 380 1600 670V900H0Z\"/><path fill=\"#08080d\" d=\"M0 760 260 570 430 730 690 500 870 760 1100 540 1280 700 1480 500 1600 690V900H0Z\"/><g fill=\"#ed102e\" opacity=\".9\"><path d=\"M1190 420h230v250h-230z\"/><path d=\"M1160 420l145-90 145 90z\"/><path d=\"M1210 370h35v-85h35v85h55v-105h35v105h55v-70h35v70h25v50h-250z\"/></g></svg>'),
  ember:'radial-gradient(circle at 32% 32%,#ed102b55 0 8%,transparent 34%),radial-gradient(circle at 82% 75%,#7c2d123d,transparent 30%),linear-gradient(135deg,#08080b 0%,#1e0b16 52%,#07070a 100%)'
});
const read=key=>{try{return localStorage.getItem(key)||''}catch{return ''}};
const write=(key,value)=>{try{if(value)localStorage.setItem(key,value);else localStorage.removeItem(key);return true}catch{return false}};
const profiles=()=>{try{const value=JSON.parse(localStorage.getItem(profileKey)||'[]');return Array.isArray(value)?value.filter(item=>item&&typeof item.name==='string'&&item.settings&&typeof item.settings==='object'):[]}catch{return []}};
const apply=()=>{
const accent=read(keys.accent)||'#ed102e';
const scale=Number(read(keys.iconScale)||'1');
document.documentElement.style.setProperty('--user-accent',/^#[0-9a-f]{6}$/i.test(accent)?accent:'#ed102e');
document.documentElement.style.setProperty('--desktop-icon-scale',String(Number.isFinite(scale)?Math.max(.8,Math.min(1.25,scale)):1));
const wallpaper=read(keys.wallpaper);
const preset=read(keys.wallpaperPreset);
const logoText=read(keys.logoText)||'R';
const logoImage=read(keys.logoImage);
const defaultEmblem='assets/redro-emblem.png';
const workspace=document.querySelector('.workspace');
if(workspace){const background=wallpaper?'linear-gradient(#08070a55,#08070a55),url('+JSON.stringify(wallpaper)+')':wallpaperPresets[preset]||'';workspace.style.backgroundImage=background;workspace.style.backgroundSize=background?'cover':'';workspace.style.backgroundPosition='center'}
['.wallpaper-glow','.wallpaper-orb','.wallpaper-mountains','.wallpaper-castle'].forEach(selector=>{const node=document.querySelector(selector);if(node)node.hidden=!!(wallpaper||wallpaperPresets[preset])});
document.querySelectorAll('.brand-mark,.profile-logo,.dock-logo').forEach(node=>{const image=logoImage||defaultEmblem;node.textContent='';node.style.backgroundImage='url('+JSON.stringify(image)+')';node.style.backgroundSize='cover';node.style.backgroundPosition='center';node.style.backgroundRepeat='no-repeat';node.style.color='transparent';node.style.textShadow='none'});
document.querySelectorAll('.hero-logo').forEach(node=>{node.textContent=logoImage?'':logoText;node.style.backgroundImage=logoImage?'url('+JSON.stringify(logoImage)+')':'';node.style.backgroundSize='contain';node.style.backgroundPosition='center';node.style.backgroundRepeat='no-repeat';node.style.color=logoImage?'transparent':'';node.style.textShadow=logoImage?'none':''});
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
window.RedroAppearance=Object.freeze({keys,read,write,profiles,apply,capture,saveProfile,applyProfile,removeProfile,reset,wallpaperPresets});
})();
