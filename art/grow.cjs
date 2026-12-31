// Original vector plates. Run from any directory with Node and sharp.
const sharp=require('sharp'),fs=require('node:fs'),path=require('node:path')
const R=(n,f)=>Array.from({length:n},(_,i)=>f(i)).join('')
let seed=14736
const rand=(n=1)=>((seed=Math.imul(seed,1664525)+1013904223>>>0)/4294967296*n)
const dark='#071f24',deep='#071719',cream='#fff2b6',gold='#f7c766',copper='#ab723d',mint='#93ffca',red='#fc6260'
const p=(d,c,e='none',w=1)=>'<path d="'+d+'" fill="'+c+'" stroke="'+e+'" stroke-width="'+w+'" stroke-linecap="round" stroke-linejoin="round"/>'
const l=(d,e,w=1)=>p(d,'none',e,w)
const o=(x,y,a,b,c,e='none',w=1)=>'<ellipse cx="'+x+'" cy="'+y+'" rx="'+a+'" ry="'+b+'" fill="'+c+'" stroke="'+e+'" stroke-width="'+w+'"/>'
const c=(x,y,a,f,e='none',w=1)=>o(x,y,a,a,f,e,w)
const a=(x,y,r,v,k=1,alpha=1)=>'<g transform="translate('+x+' '+y+') rotate('+r+') scale('+k+')" opacity="'+alpha+'">'+v+'</g>'
const f=(id)=>'url(#'+id+')'
function grad(id,colors,linear=false){
 const tag=linear?'linearGradient':'radialGradient'
 return '<'+tag+' id="'+id+'" '+(linear?'x2="0" y2="1"':'')+'>'+colors.map((z,i)=>'<stop offset="'+i/(colors.length-1)+'" stop-color="'+z+'"/>').join('')+'</'+tag+'>'
}
const defs='<defs>'+grad('pool',['#185c58','#104446','#103339','#09272c'])+grad('brass',['#ffe298','#be8843','#614027','#e7ae51','#663d2c'],true)+grad('night',['#163639','#0d2529','#071820'],true)+grad('wing',['#ffb763','#f34451','#a31849'],true)+grad('glow',['#faffcc','#ffbf47','#b34712'])+grad('leaf',['#78c58f','#156561','#092832'],true)+grad('blush',['#ffdec7','#ec8781','#af3755'],true)+grad('jade',['#dcffbf','#55e8a9','#13756b'],true)+'</defs>'
const out=path.resolve(__dirname,'../reference/Sixfold/Content/Print'),lab=path.resolve(__dirname,'../starter/BudLab/Content/Print')
async function plate(n,w,h,body,z=3){
 const b=Buffer.from('<svg xmlns="http://www.w3.org/2000/svg" width="'+(w*z)+'" height="'+(h*z)+'" viewBox="0 0 '+w+' '+h+'">'+defs+body+'</svg>')
 const buf=await sharp(b,{limitInputPixels:false}).png().toBuffer()
 for(const dir of [out,lab])fs.writeFileSync(path.join(dir,n+'.png'),buf)
}
const blade=(tone)=>p('M0 0 Q-32 -26 -6 -65 Q3 -80 3 -88 Q31 -30 0 0',tone,dark,1.2)+l('M0 0 Q-5 -25 3 -83','#80be82',.95)+R(6,i=>a(0,-8-i*8,0,l('M0 0 Q-11 -8 -14 -18 M0 0 Q12 -7 13 -16','#78b981',.65),i>3?.65:.84,.63))
const blossom=(tone,n=6)=>R(n,i=>a(0,0,i*360/n,p('M0 0 Q-26 -14 -12 -38 Q-5 -46 0 -53 Q5 -46 12 -38 Q26 -14 0 0',tone,'#632b3b',1)+l('M0 -3 L0 -44 M0 -8 Q-8 -20 -8 -31 M0 -8 Q9 -22 8 -31',cream,1)))+c(0,0,12,dark,gold,2)+R(12,i=>a(0,0,i*30,c(0,9,2,gold)))+c(0,0,5,cream)
let body=p('M0 0H1280V720H0Z',f('night'))
body+=R(22,i=>l('M'+(i*74-320)+' 720l410 -720','#386260',2))+R(12,i=>l('M0 '+(i*76)+'h1030','#1d4846',2))
let ring=c(0,0,416,deep,copper,3)+c(0,0,402,f('pool'),'#426751',2)
ring+=R(24,i=>a(0,0,i*15,l('M0 -399V-185 Q0 -120 66 -102 M0 -330Q65 -277 79 -296','#24605b',2)+p('M0 -395Q50 -360 0 -257Q-50 -360 0 -395','#123c3e','#3b7461',1.5)))
ring+=R(5,i=>c(0,0,192+45*i,'none','#31726b',1))
ring+=c(0,0,315,'#0b2429','#755d3d',3)+c(0,0,308,f('pool'),'#bfa261',2)
ring+=R(12,i=>a(0,0,i*30,p('M0 -304Q71 -234 92 -184Q41 -102 0 -58Q-41 -102 -92 -184Q-71 -234 0 -304','none','#22605a',1)+l('M0 -306V-60','#285c56')))
ring+=R(6,i=>c(0,0,i*43+57,'none','#25615d',1))
ring+=R(120,i=>a(0,0,3*i,l('M0 -305v'+(i%5?5:11),i%5?'#6c8464':gold,i%5?1:2)))
ring+=R(12,i=>a(0,0,30*i,p('M0 -310L5 -295L0 -285L-5 -295Z',gold)))
ring+=R(6,i=>a(0,0,60*i,p('M0 -8Q-68 -74 0 -156Q68 -74 0 -8','none','#347066',1.4)))+c(0,0,19,'none','#5b8b73',2)
body+=a(452,348,0,ring)
body+=R(550,i=>{let x=rand(905),y=rand(720);return a(x,y,rand(180),o(0,0,rand(2)+.3,.8,cream),1,rand(.25))})
for(let k=0;k<2;k++)body+=R(138,i=>{
 let angle=rand(Math.PI*2),rr=337+rand(184),x=452+rr*Math.cos(angle),y=348+rr*Math.sin(angle)
 if(x>910||y>780||y< -60)return ''
 return a(x,y,angle*180/Math.PI+rand(108)+34,blade(k?f('leaf'):'#0c3739'),.33+rand(.9),k?.86:.91)
})
for(const [x,y,s] of [[64,74,1.15],[137,33,.53],[32,161,.53],[804,87,.87],[869,120,.64],[104,571,.8],[37,624,1.22],[777,589,.65],[838,542,.98],[873,627,.55],[732,24,.45],[152,631,.5]]){
 body+=a(x,y,rand(90),blossom(f('blush')),s)+a(x+39,y-31,12,blossom(cream,5),s*.32)
}
body+=p('M887 0H1280V720H887Z',f('night'))+p('M883 0H893V720H883Z',f('brass'))
body+=p('M909 22H1255V693H909Z','none','#916741',1.5)+p('M915 28H1249V687H915Z','none','#5e5437')
for(let k=0;k<4;k++)body+=a([916,1248,1248,916][k],[29,29,686,686][k],k*90,p('M-6 -6H50Q19 0 14 14Q0 19 -6 50Z',f('brass'))+c(3,3,3,dark))
for(let y of [134,300,486])body+=a(1082,y,0,l('M-131 0H-12M12 0H131','#7d744e')+p('M0 -4L9 0L0 4L-9 0Z',gold))
body+=p('M22 656H856L874 674V694L858 710H23L8 694V672Z',deep,'#9b824a',1.8)+l('M24 661H852M24 705H852','#45503c')
plate('Garden',1280,720,body,2)
const legs=R(3,i=>a(-8+8*i,0,0,l('M0 -5L-4 -17L2 -23M0 5L-4 17L2 23',deep,4)+l('M0 -5L-4 -17L2 -23M0 5L-4 17L2 23',gold,1.5)))
const head=c(13,0,10,dark,deep,2)+c(17,-5,2.5,cream)+c(17,5,2.5,cream)+l('M16 -4q9 -4 9 -10M16 4q9 4 9 10',cream,1.5)
let bug=legs+head+o(-4,0,18,15,f('wing'),deep,2.8)+l('M-22 0H11 M6 -12Q14 0 6 12',deep,2.3)+R(2,i=>a(-5,i?7:-7,0,c(-7,0,3,deep)+c(4,0,3.8,deep)))+l('M-16 -8Q-10 -15 1 -12','#ffe79b',2.5)
plate('Bug',64,64,a(32,32,0,bug))
let bee=legs+head+o(-5,0,18,13,f('glow'),deep,2)+l('M-12 -11Q-17 0 -12 11 M-2 -12Q-6 0 -2 12',deep,5)
bee+=R(2,i=>a(3,i?5:-5,i?126:-126,o(11,0,13,7,'#c0fffa',dark,1.5)+l('M0 0L20 0M9 0L15 -5','#72b4aa',1.1)))
plate('Bee',64,64,a(32,32,0,bee))
const barrel=p('M0 -9L30 -7V7L0 9Z',f('brass'),deep,3)+p('M23 -10H30V10H23Z',mint,dark,2)
plate('Cannon',80,80,a(40,40,0,barrel+R(6,i=>a(0,0,30+60*i,p('M0 0Q-22 -17 0 -31Q22 -17 0 0',f('jade'),deep,2.6)+l('M0 -6V-24',dark,1)))+c(0,0,15,dark,gold,2)+c(0,0,10,f('glow'))+c(-2,-2,5,cream)))
plate('Pod',64,64,a(32,32,0,R(6,i=>a(0,0,i*60,p('M0 -4Q-11 -13 0 -28Q11 -13 0 -4',f('jade'),dark,1.8)))+c(0,0,10,cream,gold,3)))
plate('Dart',48,20,p('M1 10L23 4L45 10L23 16Z',mint,dark,1)+p('M11 10L24 7L41 10L24 13Z',cream))
plate('Halo',80,80,c(40,40,36,'none','#ffffff',1.6)+R(4,i=>a(40,40,i*90,l('M0 -30V-39','#ffffff',2.8))))
plate('Spark',24,24,p('M12 0Q13 11 24 12Q13 13 12 24Q11 13 0 12Q11 11 12 0','#ffffff'))
plate('Rosette',112,112,a(56,56,0,blossom(f('jade'))))
plate('Petal',24,44,p('M12 42Q-8 16 12 1Q32 16 12 42','#ffffff'))

