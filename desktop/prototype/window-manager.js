(()=>{
function attach(win,workspace){
const bar=win.querySelector('.window-title');
const resize=win.querySelector('.window-resize-handle');
const maximize=win.querySelector('.window-title button:nth-of-type(2)');
let drag=null;
let sizing=null;
let saved=null;
bar.addEventListener('pointerdown',event=>{
if(event.button!==0||event.target.closest('button')||win.classList.contains('maximized'))return;
const rect=win.getBoundingClientRect();
const area=workspace.getBoundingClientRect();
drag={id:event.pointerId,x:event.clientX,y:event.clientY,left:rect.left-area.left,top:rect.top-area.top};
bar.setPointerCapture(event.pointerId);
});
bar.addEventListener('pointermove',event=>{
if(!drag||drag.id!==event.pointerId)return;
const area=workspace.getBoundingClientRect();
win.style.left=Math.max(0,Math.min(drag.left+event.clientX-drag.x,area.width-win.offsetWidth))+'px';
win.style.top=Math.max(0,Math.min(drag.top+event.clientY-drag.y,area.height-60))+'px';
win.style.right='auto';win.style.bottom='auto';
});
const endDrag=event=>{if(drag&&drag.id===event.pointerId)drag=null};
bar.addEventListener('pointerup',endDrag);
bar.addEventListener('pointercancel',endDrag);
resize.addEventListener('pointerdown',event=>{
if(event.button!==0||win.classList.contains('maximized'))return;
event.preventDefault();
const rect=win.getBoundingClientRect();
sizing={id:event.pointerId,x:event.clientX,y:event.clientY,width:rect.width,height:rect.height};
resize.setPointerCapture(event.pointerId);
});
resize.addEventListener('pointermove',event=>{
if(!sizing||sizing.id!==event.pointerId)return;
const area=workspace.getBoundingClientRect();
const left=parseFloat(win.style.left)||0;
const top=parseFloat(win.style.top)||0;
win.style.width=Math.max(300,Math.min(sizing.width+event.clientX-sizing.x,area.width-left))+'px';
win.style.height=Math.max(210,Math.min(sizing.height+event.clientY-sizing.y,area.height-top))+'px';
});
const endResize=event=>{if(sizing&&sizing.id===event.pointerId)sizing=null};
resize.addEventListener('pointerup',endResize);
resize.addEventListener('pointercancel',endResize);
maximize.addEventListener('click',()=>{
if(!win.classList.contains('maximized')){
const rect=win.getBoundingClientRect();
const area=workspace.getBoundingClientRect();
saved={left:rect.left-area.left,top:rect.top-area.top,width:rect.width,height:rect.height};
win.classList.add('maximized');
return;
}
win.classList.remove('maximized');
if(saved){win.style.left=saved.left+'px';win.style.top=saved.top+'px';win.style.right='auto';win.style.bottom='auto';win.style.width=saved.width+'px';win.style.height=saved.height+'px'}
saved=null;
});
}
window.RedroWindowGeometry=Object.freeze({attach});
})();
