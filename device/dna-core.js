/* Machine DNA v0.1 — ES5 core, no Max/Live dependencies. */
(function(root){
'use strict';
var presets=[
{name:'Kick',memory:0.24,recovery:180,drift:0.045,velocity:7,accent:9,decay:0.10},
{name:'Snare',memory:0.18,recovery:110,drift:0.06,velocity:11,accent:12,decay:0.14},
{name:'Closed HH',memory:0.12,recovery:65,drift:0.08,velocity:16,accent:10,decay:0.18},
{name:'Open HH',memory:0.22,recovery:240,drift:0.07,velocity:13,accent:11,decay:0.22},
{name:'Clap',memory:0.17,recovery:130,drift:0.05,velocity:10,accent:12,decay:0.12},
{name:'Tom',memory:0.25,recovery:210,drift:0.055,velocity:9,accent:10,decay:0.16},
{name:'Perc',memory:0.16,recovery:100,drift:0.09,velocity:15,accent:14,decay:0.20}];
function clamp(x,a,b){return Math.max(a,Math.min(b,x));}
function Voice(seed){this.preset=0;this.amount=0.5;this.accent=0.5;this.threshold=100;this.seed(seed||1);}
Voice.prototype.seed=function(s){this.initial=(Math.floor(Number(s))>>>0)||1;this.reset();};
Voice.prototype.reset=function(){this.rng=this.initial;this.last=null;this.charge=0;this.drift=0;this.hits=0;};
Voice.prototype.random=function(){this.rng=(1664525*this.rng+1013904223)>>>0;return this.rng/4294967296;};
Voice.prototype.hit=function(v,t){
var p=presets[this.preset],dt=this.last===null?1e9:Math.max(0,t-this.last);
if(this.last!==null&&t<this.last){this.charge=0;this.drift=0;}
this.charge*=Math.exp(-dt/(this.recoveryOverride===undefined?p.recovery:this.recoveryOverride));
// One shared slowly moving state correlates velocity and decay.
this.drift=0.94*this.drift+0.06*(2*this.random()-1);
var noise=2*this.random()-1,a=v>=this.threshold?this.accent:0,m=this.charge;
var out=clamp(Math.round(v+this.amount*(p.velocity*(noise*0.35+this.drift*3)-m*p.memory*28)+a*p.accent),1,127);
var decay=clamp(1+this.amount*(this.drift*(this.driftOverride===undefined?p.drift:this.driftOverride)*8-m*p.memory+noise*(this.decayOverride===undefined?p.decay:this.decayOverride)*0.25)+a*0.08,0.5,1.5);
this.charge=clamp(m+0.45,0,1);this.last=t;this.hits++;
return {velocity:out,decay:decay,memory:m,drift:this.drift,accent:a,hits:this.hits};};
// Byte parser keeps note-offs, channels, realtime, sysex, CC, bend and running status.
function Midi(voice,emit,onhit,clock){this.voice=voice;this.emit=emit;this.onhit=onhit;this.clock=clock;this.note=36;this.channel=0;this.bypass=false;this.status=0;this.data=[];this.sysex=false;}
Midi.prototype.byte=function(b){
b=Math.floor(b);if(b<0||b>255)return;
if(b>=248){this.emit(b);return;}
if(this.sysex){this.emit(b);if(b===247)this.sysex=false;return;}
if(b>=128){this.data=[];this.status=b;
if(b===240){this.sysex=true;this.status=0;this.emit(b);return;}
if(b>=244||b===246){this.emit(b);this.status=0;}return;}
if(!this.status)return;
this.data.push(b);var s=this.status,hi=s&240,n=s<240?((hi===192||hi===208)?1:2):(s===242?2:1);
if(this.data.length<n)return;
var d=this.data.slice(),match=(hi===144&&d[1]>0&&(this.note<0||d[0]===this.note)&&(this.channel===0||(s&15)+1===this.channel));
if(match&&!this.bypass){var r=this.voice.hit(d[1],this.clock());d[1]=r.velocity;this.onhit(r);}
this.emit(s);for(var i=0;i<d.length;i++)this.emit(d[i]);this.data=[];if(s>=240)this.status=0;
};
var api={Voice:Voice,Midi:Midi,presets:presets,clamp:clamp};
if(typeof module!=='undefined'&&module.exports)module.exports=api;else root.MachineDNA=api;
})(this);
