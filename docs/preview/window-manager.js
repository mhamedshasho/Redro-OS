(()=>{
function attach(win,workspace){
const bar=win.querySelector('.window-title');
const resize=win.querySelector('.window-resize-handle');
const maximize=win.querySelector('.window-title button:nth-of-type(2)');
let drag=null;
let sizing=null;
let saved=null;
const isMobile=()=>window.matchMedia('(max-width:700px)').matches;
const areaRect=()=>workspace.getBoundingClientRect();
const clampWindowPosition=()=>{
const area=areaRect();
const width=win.offsetWidth;
const height=win.offsetHeight;
const margin=isMobile()?8:0;
const maxLeft=Math.max(margin,area.width-width-margin);
const maxTop=Math.max(margin,area.height-height-(isMobile()?8:60));
const left=Math.max(margin,Math.min(parseFloat(win.style.left)||0,maxLeft));
const top=Math.max(margin,Math.min(parseFloat(win.style.top)||0,maxTop));
win.style.left=`${left}px`;
win.style.top=`${top}px`;
win.style.right='auto';
win.style.bottom='auto';
};
const endInteraction=event=>{
if(drag?.id===event.pointerId)drag=null;
if(sizing?.id===event.pointerId)sizing=null;
};
bar.addEventListener('pointerdown',event=>{
if(event.button!==0||event.target.closest('button')||win.classList.contains('maximized'))return;
event.preventDefault();
const rect=win.getBoundingClientRect();
const area=areaRect();
drag={id:event.pointerId,x:event.clientX,y:event.clientY,left:rect.left-area.left,top:rect.top-area.top};
bar.setPointerCapture?.(event.pointerId);
});
bar.addEventListener('pointermove',event=>{
if(!drag||drag.id!==event.pointerId)return;
event.preventDefault();
const area=areaRect();
const margin=isMobile()?8:0;
const maxLeft=Math.max(margin,area.width-win.offsetWidth-margin);
const maxTop=Math.max(margin,area.height-win.offsetHeight-(isMobile()?8:60));
win.style.left=`${Math.max(margin,Math.min(drag.left+event.clientX-drag.x,maxLeft))}px`;
win.style.top=`${Math.max(margin,Math.min(drag.top+event.clientY-drag.y,maxTop))}px`;
win.style.right='auto';
win.style.bottom='auto';
});
bar.addEventListener('pointerup',endInteraction);
bar.addEventListener('pointercancel',endInteraction);
bar.addEventListener('lostpointercapture',event=>{if(drag?.id===event.pointerId)drag=null});
resize.addEventListener('pointerdown',event=>{
if(event.button!==0||win.classList.contains('maximized'))return;
event.preventDefault();
const rect=win.getBoundingClientRect();
sizing={id:event.pointerId,x:event.clientX,y:event.clientY,width:rect.width,height:rect.height};
resize.setPointerCapture?.(event.pointerId);
});
resize.addEventListener('pointermove',event=>{
if(!sizing||sizing.id!==event.pointerId)return;
event.preventDefault();
const area=areaRect();
const left=parseFloat(win.style.left)||0;
const top=parseFloat(win.style.top)||0;
const minWidth=isMobile()?Math.min(300,Math.max(240,area.width-16)):300;
const minHeight=isMobile()?210:210;
win.style.width=`${Math.max(minWidth,Math.min(sizing.width+event.clientX-sizing.x,area.width-left-(isMobile()?8:0)))}px`;
win.style.height=`${Math.max(minHeight,Math.min(sizing.height+event.clientY-sizing.y,area.height-top-(isMobile()?8:60)))}px`;
});
resize.addEventListener('pointerup',endInteraction);
resize.addEventListener('pointercancel',endInteraction);
resize.addEventListener('lostpointercapture',event=>{if(sizing?.id===event.pointerId)sizing=null});
maximize.addEventListener('click',()=>{
if(!win.classList.contains('maximized')){
const rect=win.getBoundingClientRect();
const area=areaRect();
saved={left:rect.left-area.left,top:rect.top-area.top,width:rect.width,height:rect.height};
win.classList.add('maximized');
return;
}
win.classList.remove('maximized');
if(saved){win.style.left=`${saved.left}px`;win.style.top=`${saved.top}px`;win.style.right='auto';win.style.bottom='auto';win.style.width=`${saved.width}px`;win.style.height=`${saved.height}px`;clampWindowPosition()}
saved=null;
});
window.addEventListener('resize',()=>{if(!win.classList.contains('maximized'))clampWindowPosition()},{passive:true});
}
window.RedroWindowGeometry=Object.freeze({attach});
})();
