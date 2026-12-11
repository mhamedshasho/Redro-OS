(()=>{
const body=document.body,base=body.dataset.dataPath||"data/site-data.json", $=selector=>document.querySelector(selector);
const menu=$(".menu"),nav=$(".links");
if(menu&&nav){menu.addEventListener("click",()=>{const open=nav.classList.toggle("open");menu.setAttribute("aria-expanded",String(open));});nav.addEventListener("click",event=>{if(event.target.closest("a")){nav.classList.remove("open");menu.setAttribute("aria-expanded","false");}});}
const node=(tag,className,text)=>{const element=document.createElement(tag);if(className)element.className=className;if(text!==undefined)element.textContent=text;return element;};
const makeLink=(text,url)=>{const anchor=node("a","btn",text);anchor.href=url;anchor.target="_blank";anchor.rel="noopener noreferrer";return anchor;};
const formatSize=bytes=>{if(!Number.isFinite(bytes)||bytes<=0)return "الحجم غير معروف";const units=["B","KB","MB","GB"];let value=bytes,index=0;while(value>=1024&&index<units.length-1){value/=1024;index++;}return value.toFixed(index===0?0:1)+" "+units[index];};
const assetKind=name=>{const lower=name.toLowerCase();if(lower.endsWith(".iso"))return "صورة ISO";if(lower.endsWith(".pkg.tar.zst"))return "حزمة Arch Linux";if(lower.includes("sha256")||lower.endsWith(".sha256"))return "بصمة تحقق";if(lower.endsWith(".sig"))return "توقيع";return "ملف إصدار";};
const renderRelease=async(host,repository)=>{
 host.replaceChildren(node("div","empty","جارٍ جلب الإصدارات من GitHub..."));
 try{
  const response=await fetch("https://api.github.com/repos/"+repository+"/releases?per_page=15",{headers:{Accept:"application/vnd.github+json"}});
  if(!response.ok)throw new Error("GitHub API "+response.status);
  const releases=(await response.json()).filter(release=>!release.draft);
  const latest=releases.find(release=>release.assets.some(asset=>{const name=asset.name.toLowerCase();return name.endsWith(".iso")||name.endsWith(".pkg.tar.zst");}))||releases[0];
  host.replaceChildren();
  if(!latest){host.append(node("div","empty","لا توجد إصدارات منشورة تحتوي على ملفات تنزيل حالياً."),makeLink("فتح GitHub Releases","https://github.com/"+repository+"/releases"));return;}
  const assets=latest.assets||[],hasIso=assets.some(asset=>asset.name.toLowerCase().endsWith(".iso")),hasPackage=assets.some(asset=>asset.name.toLowerCase().endsWith(".pkg.tar.zst"));
  const card=node("article","release-card"),heading=node("div","release"),titleGroup=node("div","");
  titleGroup.append(node("h3","release-title",latest.name||latest.tag_name));
  titleGroup.append(node("div","release-meta",latest.tag_name+" · "+(latest.published_at?new Date(latest.published_at).toLocaleDateString("ar"):"تاريخ النشر غير متاح")));
  heading.append(titleGroup,node("span","tag "+(latest.prerelease?"progress":"done"),latest.prerelease?"إصدار تجريبي":"إصدار منشور"));card.append(heading);
  const flags=node("div","release-flags");flags.append(node("span","tag "+(hasIso?"done":"progress"),hasIso?"ISO متاح":"لا يوجد ISO في هذا الإصدار"));flags.append(node("span","tag "+(hasPackage?"done":"planned"),hasPackage?"حزم Arch متاحة":"لا توجد حزم Arch"));card.append(flags);
  if(latest.body)card.append(node("p","release-description",latest.body.slice(0,1800)));
  card.append(node("h4","","الملفات المرفقة"));
  if(!assets.length)card.append(node("div","empty","هذا الإصدار لا يحتوي على ملفات مرفقة."));
  const list=node("div","release-assets");
  assets.forEach(asset=>{const row=node("div","asset-row"),info=node("div","asset-info");info.append(node("strong","",asset.name),node("small","",formatSize(asset.size)),node("span","asset-type",assetKind(asset.name)));row.append(info,makeLink("تنزيل الملف",asset.browser_download_url));list.append(row);});
  if(assets.length)card.append(list);
  const actions=node("div","actions");actions.append(makeLink("ملاحظات الإصدار على GitHub",latest.html_url));card.append(actions);host.append(card);
 }catch(error){host.replaceChildren(node("div","empty","تعذر جلب GitHub Releases الآن. يمكنك فتح صفحة الإصدارات مباشرة."),makeLink("فتح GitHub Releases","https://github.com/"+repository+"/releases"));}
};
async function init(){
 let data;
 try{const response=await fetch(base,{cache:"no-store"});if(!response.ok)throw new Error("Project data unavailable");data=await response.json();}
 catch(error){document.querySelectorAll("[data-data]").forEach(element=>element.textContent="تعذر تحميل بيانات المشروع حالياً.");document.querySelectorAll("[data-release]").forEach(host=>host.replaceChildren(node("div","empty","تعذر تحميل بيانات المشروع."),makeLink("GitHub Releases","https://github.com/mhamedshasho/Redro-OS/releases")));return;}
 document.querySelectorAll("[data-updates]").forEach(host=>{host.replaceChildren();(data.updates||[]).forEach(update=>{const card=node("article","item"),top=node("div","release"),info=node("div","");info.append(node("h3","",update.title),node("small","",update.date+" · "+update.type));top.append(info,node("span","tag "+(update.status==="verified"?"done":"planned"),update.statusLabel));card.append(top,node("p","",update.summary));if(Array.isArray(update.changes)&&update.changes.length){const list=node("ul","");update.changes.forEach(change=>list.append(node("li","",change)));card.append(list);}host.append(card);});});
 document.querySelectorAll("[data-issues]").forEach(host=>{host.replaceChildren();(data.knownIssues||[]).forEach(issue=>{const card=node("article","item");card.append(node("h3","",issue.title),node("p","",issue.detail),node("small","",issue.area+" · "+issue.status));host.append(card);});});
 document.querySelectorAll("[data-roadmap]").forEach(host=>{host.replaceChildren();(data.roadmap||[]).forEach(item=>{const card=node("article","item"),row=node("div","release");row.append(node("h3","",item.title),node("span","tag "+(item.status==="done"?"done":item.status==="in-progress"?"progress":"planned"),item.statusLabel));card.append(row,node("p","",item.detail));host.append(card);});});
 document.querySelectorAll("[data-components]").forEach(host=>{host.replaceChildren();(data.components||[]).forEach(component=>{const card=node("article","card");card.append(node("span","tag "+component.status,component.statusLabel),node("h3","",component.name),node("p","",component.detail));host.append(card);});});
 document.querySelectorAll("[data-release]").forEach(host=>renderRelease(host,data.repository));
 document.querySelectorAll("[data-project-name]").forEach(element=>element.textContent=data.name);
 document.querySelectorAll("[data-updated]").forEach(element=>element.textContent=data.lastReviewed);
}
init();
})();