(()=>{
const body=document.body,base=body.dataset.dataPath||"data/site-data.json",$=selector=>document.querySelector(selector);
const menu=$(".menu"),nav=$(".links");
if(menu&&nav){menu.addEventListener("click",()=>{const open=nav.classList.toggle("open");menu.setAttribute("aria-expanded",String(open));});nav.addEventListener("click",event=>{if(event.target.closest("a")){nav.classList.remove("open");menu.setAttribute("aria-expanded","false");}});}
const node=(tag,className,text)=>{const el=document.createElement(tag);if(className)el.className=className;if(text!==undefined)el.textContent=text;return el;};
const makeLink=(text,url)=>{const a=node("a","btn",text);a.href=url;a.target="_blank";a.rel="noopener noreferrer";return a;};
const formatSize=bytes=>{if(!Number.isFinite(bytes)||bytes<=0)return "الحجم غير معروف";const units=["B","KB","MB","GB"];let value=bytes,index=0;while(value>=1024&&index<units.length-1){value/=1024;index++;}return value.toFixed(index===0?0:1)+" "+units[index];};
const assetKind=name=>{const n=name.toLowerCase();if(n.endsWith(".iso"))return "صورة ISO";if(n.endsWith(".iso.xz"))return "أرشيف ISO مضغوط";if(/\.iso\.xz\.part-\d+$/.test(n))return "جزء من أرشيف ISO المضغوط";if(/\.iso\.part-\d+$/.test(n))return "جزء من صورة ISO";if(n==="reassemble-iso.txt")return "تعليمات إعادة التجميع";if(n==="iso-parts-sha256sums"||n==="compressed-parts-sha256sums")return "بصمات أجزاء الأرشيف";if(n.endsWith(".pkg.tar.zst"))return "حزمة Arch Linux";if(n.includes("sha256")||n.endsWith(".sha256"))return "بصمة SHA-256";if(n.endsWith(".sig"))return "توقيع";if(n.endsWith(".db")||n.endsWith(".files"))return "بيانات المستودع";return "ملف إصدار";};
const hasIso=r=>(r.assets||[]).some(a=>{const n=a.name.toLowerCase();return n.endsWith(".iso")||n.endsWith(".iso.xz")||/\.iso\.xz\.part-\d+$/.test(n)||/\.iso\.part-\d+$/.test(n);});
const hasPackage=r=>(r.assets||[]).some(a=>a.name.toLowerCase().endsWith(".pkg.tar.zst"));
const dateText=value=>value?new Date(value).toLocaleDateString("ar",{year:"numeric",month:"long",day:"numeric"}):"تاريخ النشر غير متاح";
const addAssets=(card,assets)=>{
 const list=node("div","release-assets");
 assets.forEach(asset=>{const row=node("div","asset-row"),info=node("div","asset-info");info.append(node("strong","",asset.name),node("small","",formatSize(asset.size)),node("span","asset-type",assetKind(asset.name)));row.append(info,makeLink("تنزيل الملف",asset.browser_download_url));list.append(row);});
 if(assets.length)card.append(list);else card.append(node("div","empty","لا توجد ملفات مرفقة بهذا الإصدار."));
};
const renderFeatured=(host,releases,repository)=>{
 const latest=releases.filter(hasIso).sort((a,b)=>new Date(b.published_at||b.created_at)-new Date(a.published_at||a.created_at))[0]||releases[0];
 host.replaceChildren();
 if(!latest){host.append(node("div","empty","لا توجد إصدارات منشورة حالياً."),makeLink("فتح GitHub Releases","https://github.com/"+repository+"/releases"));return;}
 const card=node("article","release-card"),heading=node("div","release"),title=node("div","");
 title.append(node("h3","release-title",latest.name||latest.tag_name),node("div","release-meta",latest.tag_name+" · "+dateText(latest.published_at)));
 heading.append(title,node("span","tag "+(latest.prerelease?"progress":"done"),latest.prerelease?"إصدار تجريبي":"إصدار غير تجريبي منشور"));card.append(heading);
 const flags=node("div","release-flags");
 flags.append(node("span","tag "+(hasIso(latest)?"done":"progress"),hasIso(latest)?"ملفات ISO أو أجزاء ISO مرفقة":"لا توجد ملفات ISO"));
 flags.append(node("span","tag "+(hasPackage(latest)?"done":"planned"),hasPackage(latest)?"حزمة Arch مرفقة":"لا توجد حزمة Arch"));
 card.append(flags);
 card.append(node("p","release-description","نشر هذا الإصدار لا يثبت وحده نجاح الإقلاع أو التثبيت أو توافق العتاد. راجع ملاحظات الإصدار وتحقق من بصمة الملف قبل الاستخدام."));
 if(latest.body)card.append(node("p","release-description",latest.body.slice(0,1200)));
 addAssets(card,latest.assets||[]);
 const actions=node("div","actions");actions.append(makeLink("ملاحظات الإصدار على GitHub",latest.html_url));card.append(actions);host.append(card);
};
const renderArchive=(host,releases,repository)=>{
 const filters=$("[data-release-filters]"),count=$("[data-release-count]");
 let active="all";
 const draw=()=>{
  const visible=releases.filter(r=>{
   if(active==="official")return !r.prerelease;
   if(active==="testing")return r.prerelease;
   if(active==="iso")return hasIso(r);
   if(active==="package")return hasPackage(r);
   return true;
  });
  count.textContent="عرض "+visible.length+" من "+releases.length+" إصداراً";
  host.replaceChildren();
  if(!visible.length){host.append(node("div","empty","لا توجد إصدارات تطابق هذا التصنيف."));return;}
  visible.forEach(release=>{
   const card=node("article","release-card history-card"),heading=node("div","release"),title=node("div","");
   title.append(node("h3","release-title",release.name||release.tag_name),node("div","release-meta",release.tag_name+" · "+dateText(release.published_at)));
   heading.append(title,node("span","tag "+(release.prerelease?"progress":"done"),release.prerelease?"تجريبي":"غير تجريبي"));card.append(heading);
   const tags=node("div","release-flags");
   if(hasIso(release))tags.append(node("span","tag done","ISO / أجزاء ISO"));
   if(hasPackage(release))tags.append(node("span","tag planned","Arch package"));
   if(!(release.assets||[]).length)tags.append(node("span","tag","بلا ملفات"));
   card.append(tags);
   if(release.body)card.append(node("p","release-description",release.body.slice(0,500)));
   addAssets(card,release.assets||[]);
   const actions=node("div","actions");actions.append(makeLink("تفاصيل الإصدار",release.html_url));card.append(actions);
   host.append(card);
  });
 };
 if(filters){
  filters.addEventListener("click",event=>{
   const button=event.target.closest("button[data-filter]");if(!button)return;
   active=button.dataset.filter;
   filters.querySelectorAll("button[data-filter]").forEach(item=>item.setAttribute("aria-pressed",String(item===button)));
   draw();
  });
 }
 draw();
};
const loadReleases=async(repository)=>{
 const response=await fetch("https://api.github.com/repos/"+repository+"/releases?per_page=30",{headers:{Accept:"application/vnd.github+json"}});
 if(!response.ok)throw new Error("GitHub API "+response.status);
 return (await response.json()).filter(release=>!release.draft);
};
async function init(){
 let data;
 try{const response=await fetch(base,{cache:"no-store"});if(!response.ok)throw new Error("Project data unavailable");data=await response.json();}
 catch(error){document.querySelectorAll("[data-data]").forEach(el=>el.textContent="تعذر تحميل بيانات المشروع حالياً.");document.querySelectorAll("[data-release],[data-release-archive]").forEach(host=>host.replaceChildren(node("div","empty","تعذر تحميل بيانات المشروع. افتح GitHub Releases مباشرة."),makeLink("GitHub Releases","https://github.com/mhamedshasho/Redro-OS/releases")));return;}
 document.querySelectorAll("[data-updates]").forEach(host=>{host.replaceChildren();(data.updates||[]).forEach(update=>{const card=node("article","item"),top=node("div","release"),info=node("div","");info.append(node("h3","",update.title),node("small","",update.date+" · "+update.type));top.append(info,node("span","tag "+(update.status==="verified"?"done":"planned"),update.statusLabel));card.append(top,node("p","",update.summary));if(Array.isArray(update.changes)&&update.changes.length){const list=node("ul","");update.changes.forEach(change=>list.append(node("li","",change)));card.append(list);}host.append(card);});});
 document.querySelectorAll("[data-issues]").forEach(host=>{host.replaceChildren();(data.knownIssues||[]).forEach(issue=>{const card=node("article","item");card.append(node("h3","",issue.title),node("p","",issue.detail),node("small","",issue.area+" · "+issue.status));host.append(card);});});
 document.querySelectorAll("[data-roadmap]").forEach(host=>{host.replaceChildren();(data.roadmap||[]).forEach(item=>{const card=node("article","item"),row=node("div","release");row.append(node("h3","",item.title),node("span","tag "+(item.status==="done"?"done":item.status==="in-progress"?"progress":"planned"),item.statusLabel));card.append(row,node("p","",item.detail));host.append(card);});});
 document.querySelectorAll("[data-components]").forEach(host=>{host.replaceChildren();(data.components||[]).forEach(component=>{const card=node("article","card");card.append(node("span","tag "+component.status,component.statusLabel),node("h3","",component.name),node("p","",component.detail));host.append(card);});});
 document.querySelectorAll("[data-project-name]").forEach(el=>el.textContent=data.name);
 document.querySelectorAll("[data-updated]").forEach(el=>el.textContent=data.lastReviewed);
 const featured=document.querySelectorAll("[data-release]"),archive=document.querySelector("[data-release-archive]");
 try{const releases=await loadReleases(data.repository);featured.forEach(host=>renderFeatured(host,releases,data.repository));if(archive)renderArchive(archive,releases,data.repository);}
 catch(error){[...featured,...(archive?[archive]:[])].forEach(host=>{host.replaceChildren(node("div","empty","تعذر جلب سجل GitHub الآن. حاول لاحقاً أو افتح صفحة الإصدارات مباشرة."),makeLink("فتح GitHub Releases","https://github.com/"+data.repository+"/releases"));});}
}
init();
})();