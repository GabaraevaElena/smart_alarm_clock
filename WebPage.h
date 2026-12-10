#pragma once
#include <Arduino.h>
const char WEB_PAGE[] PROGMEM=R"WEGGUP(<!doctype html>
<html lang="ru"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>WeggUp · Рассвет</title><style>
:root{color-scheme:dark;--bg:#111827;--card:#1d293b;--ink:#f4f2ed;--muted:#b6c3d6;--gold:#ffd27b;--line:#38475c}*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--ink);font:16px/1.55 system-ui,sans-serif}main{max-width:960px;padding:28px 18px 50px;margin:auto}header{display:flex;justify-content:space-between;gap:16px;align-items:center}.brand{font-size:21px;font-weight:750;letter-spacing:.06em}.muted,small{color:var(--muted)}h1{font-size:clamp(30px,6vw,48px);line-height:1.15;margin:16px 0}h2{font-size:20px;margin:0 0 15px}p{margin:10px 0}.pill{border:1px solid var(--line);border-radius:30px;padding:6px 12px;font-size:13px}.hero{padding:22px 0 12px}.clock{font-size:clamp(42px,9vw,66px);font-weight:700;letter-spacing:.04em;font-variant-numeric:tabular-nums;line-height:1.2}.grid{display:grid;grid-template-columns:1fr 1fr;gap:18px}.card{background:var(--card);border:1px solid var(--line);border-radius:20px;padding:22px}.wide{grid-column:1/-1}label{display:block;margin:12px 0 5px}input{max-width:100%;width:100%;font:inherit;border:1px solid #65758d;border-radius:10px;padding:10px 12px;background:#111d2d;color:var(--ink)}input[type=time]{font-size:26px;font-variant-numeric:tabular-nums}input[type=checkbox]{width:20px;height:20px;accent-color:var(--gold)}.check{display:flex;gap:10px;align-items:center}.row{display:flex;gap:10px;align-items:center;flex-wrap:wrap}button{font:inherit;font-weight:600;border:1px solid #65758d;border-radius:11px;min-height:46px;padding:10px 16px;background:#293b52;color:var(--ink);cursor:pointer}button.primary{background:var(--gold);border-color:var(--gold);color:#30230c}button.stop{background:#7c2834;border-color:#d78590;color:white;width:100%;font-size:18px}button:disabled{opacity:.42;cursor:default}.actions{margin-top:18px}button:focus-visible,input:focus-visible,summary:focus-visible{outline:3px solid #9abfff;outline-offset:3px}#message{margin:16px 0;padding:13px 16px;background:#223b34;border:1px solid #477667;border-radius:12px;min-height:50px}#message.error{background:#492630;border-color:#ac6774}.notice{border-left:3px solid var(--gold);padding-left:14px;color:#ffe4b4}summary{cursor:pointer;font-weight:700}details p{font-size:14px}.status{font-size:22px;font-weight:650;margin:0}.values{display:flex;justify-content:space-between;gap:12px;font-size:14px;color:var(--muted)}progress{width:100%;height:8px;accent-color:var(--gold)}svg{width:100%;max-height:160px;display:block;margin:10px auto}.note{font-size:13px}#netState{overflow-wrap:anywhere}footer{margin-top:25px;color:var(--muted);font-size:13px}.numbers{display:grid;grid-template-columns:1fr 1fr;gap:0 15px}.danger-note{color:#ffd4b5}@media(max-width:640px){.grid{grid-template-columns:1fr}.card{padding:18px}.wide{grid-column:auto}header{align-items:flex-start}.pill{max-width:155px}.row button{flex:1}main{padding-top:18px}}
select,textarea{width:100%;font:inherit;background:#111d2d;color:var(--ink);border:1px solid #65758d;border-radius:10px;padding:8px}textarea{box-sizing:border-box}</style></head><body><main>
<header><div class="brand">WEGGUP <span style="color:var(--gold)">☀</span></div><span class="pill" id="linkState">Подключение…</span></header>
<div class="hero"><p class="muted">Твой домашний рассвет</p><h1>Утро начинается со света</h1><div class="clock" id="clock">--:--</div><p class="muted">Москва · UTC+3</p></div>
<div id="message" role="status" aria-live="polite">Получаем состояние будильника…</div>
<div class="grid">
<section class="card"><h2>Время подъёма</h2>
<form id="alarmForm"><label for="alarmTime">Крайнее время подъёма по Москве</label><input id="alarmTime" name="time" type="time" value="07:30" required>
<label class="check"><input id="enabled" type="checkbox">Повторять каждый день</label>
<p class="note muted">Будильник ждёт подтверждённое движение в последние 30 минут. Если движения нет, подъём начнётся в указанное время.</p>
<button class="primary actions" type="submit">Сохранить будильник</button></form>
<p class="note" id="alarmState">Настройки ещё не загружены</p>
</section>
<section class="card"><h2>Сейчас</h2><p class="status" id="phase">Ожидание</p>
<svg viewBox="0 0 330 165" role="img" aria-label="Расчётное положение шара на дуге">
<path d="M35 140 A130 130 0 0 1 295 140" fill="none" stroke="#65758d" stroke-width="2" stroke-dasharray="4 6"/>
<g fill="#b8c5de"><circle cx="35" cy="140" r="5"/><circle cx="48" cy="84" r="5"/><circle cx="84" cy="38" r="5"/><circle cx="136" cy="13" r="5"/><circle cx="194" cy="13" r="5"/><circle cx="246" cy="38" r="5"/><circle cx="282" cy="84" r="5"/><circle cx="295" cy="140" r="5"/></g>
<circle id="sun" cx="35" cy="140" r="13" fill="#ffd27b"/>
</svg>
<div class="values"><span id="position">Ноль не задан</span><span id="light">Свет 0%</span></div>
<progress id="progress" max="100" value="0" aria-label="Пройденная часть дуги"></progress>
<p class="note muted">Положение рассчитано по отправленным шагам. Датчик пока не контролирует угол.</p>
<button class="stop" id="stop" type="button">Остановить будильник</button>
<p class="note muted">Останавливает движение, гасит свет и выключает звук. Повторение на завтра остаётся включённым.</p>
</section>
<section class="card"><h2>Движение во сне</h2>
<p id="activityState" role="status"></p><p>Закрепи датчик там, где он чувствует движение спящего. После включения оставь его в покое на 10 секунд.</p>
<button id="calibrate" type="button">Измерить шум заново</button>
<p class="note muted">Для раннего подъёма нужны движения в нескольких интервалах. Пока работает механизм или звучит проба, раннее срабатывание заблокировано.</p></section>
<section class="card"><h2>Звук подъёма</h2>
<label for="soundChoice">Мелодия</label><select id="soundChoice"><option value="birds">Птицы · трель</option><option value="bell">Двойной сигнал</option><option value="custom">Моя мелодия</option></select>
<div id="customBox" hidden><label for="soundFile">Аудиофайл или файл нот TXT</label><input id="soundFile" type="file" accept="audio/*,.wav,.mp3,.txt">
<label for="startSec">Начать с секунды</label><input id="startSec" type="number" value="0" min="0" step="0.1">
<label for="clipSec">Длительность фрагмента, 1–60 секунд</label><input id="clipSec" type="number" value="12" min="1" max="60" step="1"><p class="note muted">Браузер переводит выбранный фрагмент в одноголосные тоны. Короткий фрагмент точнее передаёт быстрые трели. Для файла нот используются все строки. Можно также вставить ноты ниже.</p>
<label for="notes">Частота,длительность в мс · 0 означает паузу</label><textarea id="notes" rows="3" placeholder="1300,200 0,100 1600,300"></textarea>
</div>
<p id="soundState" class="note"></p>
<div class="row"><button id="saveSound" type="button">Сохранить мелодию</button><button id="previewSound" type="button">Послушать сохранённую</button><button id="mute" type="button">Выключить звук</button></div></section>
<section class="card wide"><h2>Подготовка механизма</h2>
<p class="notice" id="readyState">После каждого включения нужно задать начальное положение.</p>
<p>Сначала проверь направление короткими командами. Установи шар в начало дуги и нажми «Здесь ноль». Первый проверочный угол — <b>10°</b>. После проверки механики задай <b>180°</b> для полукруга.</p>
<div class="row actions"><button type="button" data-command="jogMinus">← Короткий шаг</button><button type="button" data-command="jogPlus">Короткий шаг →</button><button type="button" data-command="zero">Здесь ноль</button></div>
<div class="row actions"><button class="primary" type="button" data-command="start">Проверить рассвет</button><button type="button" data-command="return">Вернуть в ноль</button><button type="button" data-command="forget">Сбросить ноль</button></div>
<p class="note muted">Стрелки обозначают условные направления. Если привод направлен к упору, останови его. Автоматического поиска нуля и защиты по концевику пока нет.</p>
</section>
<section class="card"><details open><summary>Движение и яркость</summary>
<form id="motionForm"><div class="numbers">
<div><label for="angle">Угол дуги, °</label><input id="angle" type="number" min="1" max="180" step="1" value="10" required></div>
<div><label for="riseSeconds">Рассвет, секунд</label><input id="riseSeconds" type="number" min="5" max="3600" step="1" value="60" required></div>
<div><label for="holdSeconds">Свет после, секунд</label><input id="holdSeconds" type="number" min="0" max="3600" step="1" value="60" required></div>
<div><label for="maxLight">Яркость, 1–255</label><input id="maxLight" type="number" min="1" max="255" step="1" value="180" required></div></div>
<label class="check"><input id="reverse" type="checkbox">Обратное направление рассвета</label>
<p class="note muted">После свечения шар сам вернётся в ноль с постепенным затуханием. Возврат занимает не менее 5 минут. Угол верен только при правильном числе шагов и передаточном отношении в Config.h.</p>
<button type="submit">Сохранить параметры</button></form>
</details></section>
<section class="card"><h2>Время и подключение</h2>
<p id="timeState">Время ещё не установлено</p><button id="sync" type="button">Передать время с телефона</button>
<p class="note muted">Время телефона должно быть верным. Часовой пояс телефона не влияет на часы: будильник показывает Москву.</p>
<details><summary>Домашний Wi-Fi для точного времени</summary><p>При доступе в интернет время синхронизируется автоматически. Подходит сеть 2,4 ГГц. Точка WeggUp-Setup остаётся доступной.</p>
<form id="networkForm"><label for="ssid">Название Wi-Fi</label><input id="ssid" autocomplete="off" maxlength="32"><label for="password">Пароль Wi-Fi</label><input id="password" type="password" autocomplete="new-password" maxlength="63" placeholder="Введи пароль при сохранении"><button class="actions" type="submit">Подключить</button></form>
<p class="note muted">Чтобы отключить домашний Wi-Fi, очисти оба поля и сохрани.</p></details><p class="note" id="netState">Домашний Wi-Fi не подключён</p>
</section>
<section class="card wide"><details><summary>Проверка датчика и подключения</summary><p id="diagnostics">Ожидаем данные…</p><p>LM393 здесь показывает только уровень OUT. Перекрой и открой щель: значение должно меняться. Автоматическое определение начального положения требует отдельной настройки метки и полярности датчика.</p><p class="danger-note">Для A4988: 3,3 В — питание логики VDD. Силовой VMOT требует 8–35 В, в твоей схеме 12 В. На вход 5V платы ESP32 идут 5 В с LM2596. Все GND должны быть соединены.</p><p>После сдвига рычага вручную или пропуска шагов сбрось и заново задай ноль. Кнопка сайта не отключает питание обмоток двигателя.</p></details></section>
</div><footer>Настройки хранятся в ESP32. Сайт работает локально, без отдельного хостинга. Изображения фаз на корпусе — отметки пути; фазы сна и лунный календарь не вычисляются.</footer>
</main><script>
'use strict';
const $=id=>document.getElementById(id);
let last=null,initial=true,pollRunning=false,commandPending=false;
function notify(text,error=false){$('message').textContent=text;$('message').className=error?'error':'';}
async function api(path,data){
 const controller=new AbortController();const timer=setTimeout(()=>controller.abort(),5000);
 try{
  const options={signal:controller.signal,cache:'no-store'};
  if(data){options.method='POST';options.headers={'Content-Type':'application/x-www-form-urlencoded','X-WeggUp':'1'};options.body=new URLSearchParams(data);}
  const r=await fetch(path,options);const value=await r.json();if(!r.ok)throw new Error(value.message||'Ошибка ESP32');return value;
 }catch(e){if(e.name==='AbortError')throw new Error('ESP32 не ответила. Проверь Wi-Fi и состояние механизма.');throw e;}finally{clearTimeout(timer);}
}
function controls(s){
 document.querySelectorAll('[data-command]').forEach(b=>{
  const c=b.dataset.command;let allowed=s.hardwareReady&&!s.busy;
  if(c==='start')allowed=allowed&&s.ready;
  if(c==='return')allowed=allowed&&s.positionKnown&&!s.fault;
  if(c==='jogPlus'||c==='jogMinus')allowed=allowed&&!s.fault;
  b.disabled=!allowed||commandPending;
 });
 $('motionForm').querySelector('button').disabled=!s.canConfigure||commandPending;
}
function render(s){
 last=s;$('linkState').textContent='Связь с ESP32 есть';$('clock').textContent=s.clock;
 $('phase').textContent=s.phase;$('light').textContent='Свет '+Math.round(s.light/255*100)+'%';
 $('position').textContent=s.positionKnown?Math.round(s.progress*100)+'% дуги':'Ноль не задан';$('progress').value=s.progress*100;
 const a=Math.PI*(1-s.progress);$('sun').setAttribute('cx',165+130*Math.cos(a));$('sun').setAttribute('cy',140-130*Math.sin(a));
 $('readyState').textContent=!s.hardwareReady?'Ошибка запуска управления. Перезапусти ESP32.':!s.positionKnown?'Нужно задать исходное положение после включения.':s.busy?'Цикл выполняется.':s.ready?'Механизм в нуле, запуск разрешён.':'Механизм остановлен вне нуля. Нажми «Вернуть в ноль».';
 $('alarmState').textContent=s.enabled?'Сохранено: каждый день, крайнее время '+s.alarm+' по Москве':'Ежедневный будильник выключен';
 $('timeState').textContent=s.timeValid?'Время установлено. После отключения питания оно потребует синхронизации.':'На дисплее ----. Передай время или подключи домашний Wi-Fi.';
 $('netState').textContent=s.connected?'Домашняя сеть подключена. Адрес будильника: http://'+s.ip:'Домашняя сеть не подключена. Локальный сайт доступен.';
 $('diagnostics').textContent='Датчик GPIO13: '+(s.sensor?'HIGH':'LOW')+' · Командных шагов: '+s.steps+' / '+s.travelSteps+' · Деление шага: 1/'+s.microsteps;
 $('activityState').textContent='ADXL345 · '+s.sensorState+(s.sensorState==='Готов'?' · движение '+s.mg+' мг, порог '+s.threshold+' мг (тысячные доли g)':'');
 $('soundState').textContent=(s.buzzReady?'Сохранено: '+({custom:'Моя мелодия',birds:'Птицы',bell:'Двойной сигнал'}[s.sound]):'Звуковой выход недоступен')+(s.playing?' · звучит':'');
 if(initial){
  $('soundChoice').value=s.sound;$('soundChoice').onchange();
  $('alarmTime').value=s.alarm;$('enabled').checked=s.enabled;
  ['angle','riseSeconds','holdSeconds','maxLight'].forEach(k=>$(k).value=s[k]);$('reverse').checked=s.reverse;$('ssid').value=s.ssid;
  notify(s.event);initial=false;
 }
 controls(s);
}
async function poll(){
 if(pollRunning)return;pollRunning=true;
 try{const s=await api('/api/status');if(last&&s.event!==last.event)notify(s.event);render(s);}
 catch(e){$('linkState').textContent='Нет связи с ESP32';notify(e.message,true);}
 finally{pollRunning=false;}
}
async function action(path,data,button){
 if(button)button.disabled=true;
 try{const value=await api(path,data);notify(value.message);await poll();return true;}
 catch(e){notify(e.message,true);return false;}
 finally{if(button)button.disabled=false;if(last)controls(last);}
}
$('alarmForm').addEventListener('submit',e=>{e.preventDefault();action('/api/alarm',{time:$('alarmTime').value,enabled:$('enabled').checked?'1':'0'},e.currentTarget.querySelector('button'));});
$('motionForm').addEventListener('submit',e=>{
 e.preventDefault();const data={reverse:$('reverse').checked?'1':'0'};['angle','riseSeconds','holdSeconds','maxLight'].forEach(k=>data[k]=$(k).value);action('/api/motion/settings',data,e.currentTarget.querySelector('button'));
});
$('networkForm').addEventListener('submit',async e=>{e.preventDefault();const button=e.currentTarget.querySelector('button');if(await action('/api/network',{ssid:$('ssid').value,password:$('password').value},button))$('password').value='';});
$('sync').addEventListener('click',e=>action('/api/time',{epoch:String(Math.floor(Date.now()/1000))},e.currentTarget));
$('stop').addEventListener('click',()=>action('/api/motor',{command:'stop'}));
document.querySelectorAll('[data-command]').forEach(button=>button.addEventListener('click',async()=>{
 if(commandPending)return;
 const command=button.dataset.command;
 if(command==='zero'&&!confirm('Шар физически стоит в начале дуги? После подтверждения это положение будет считаться нулём.'))return;
 commandPending=true;if(last)controls(last);
 try{await action('/api/motor',{command},button);}finally{commandPending=false;if(last)controls(last);}
}));
// Pick the strongest musical pitch in each 50 ms frame of the mono recording.
function extractNotes(signal, rate) {
 const durationMs=Math.ceil(signal.length*1000/rate);
 const stepMs=Math.max(50,Math.ceil(durationMs/240));
 const frame=Math.round(rate*0.05), stride=Math.round(rate*stepMs/1000);
 const frames=Math.min(240,Math.ceil(signal.length/stride));
 const bands=[];
 for(let midi=51;midi<=107;midi++){
   const hz=Math.round(440*Math.pow(2,(midi-69)/12));
   if(hz<rate/2)bands.push([hz,2*Math.cos(2*Math.PI*hz/rate)]);
 }
 const window=Array.from({length:frame},(_,i)=>0.5-0.5*Math.cos(2*Math.PI*i/(frame-1)));
 const peaks=[];
 for(let j=0;j<frames;j++){
   const x=window.map((w,i)=>w*(signal[j*stride+i]||0));
   let power=0, pitch=0;
   for(const [hz,coef] of bands){
     let a=0,b=0;
     for(const sample of x){const next=sample+coef*a-b;b=a;a=next;}
     const strength=a*a+b*b-coef*a*b;
     if(strength>power){power=strength;pitch=hz;}
   }
   peaks.push([pitch,power]);
 }
 const floor=Math.max(0.001,...peaks.map(p=>p[1]*0.003));
 const notes=[];
 for(const [j,[pitch,power]] of peaks.entries()){
   const hz=power>floor?pitch:0,prev=notes[notes.length-1];
   const ms=Math.min(stepMs,durationMs-j*stepMs);
   if(ms<30)continue;
   if(prev&&prev[0]===hz&&prev[1]+ms<=5000)prev[1]+=ms;else notes.push([hz,ms]);
 }
 if(!notes.some(n=>n[0]))throw Error('Фрагмент слишком тихий. Выбери другое начало.');
 return notes.map(n=>n.join(',')).join(' ');
}
async function fromFile(file,start,length){
 if(file.size>8*1024*1024)throw Error('Выбери файл до 8 МБ или короткий фрагмент.');
 if(/\.txt$/i.test(file.name))return (await file.text()).trim();
 const Offline=window.OfflineAudioContext||window.webkitOfflineAudioContext;
 if(!Offline)throw Error('Этот браузер не умеет читать аудио. Можно загрузить TXT с нотами.');
 const rate=12000;
 const decoder=new Offline(1,1,rate);
 let audio;
 try{audio=await decoder.decodeAudioData(await file.arrayBuffer());}
 catch(e){throw Error('Браузер не смог открыть запись. Попробуй WAV, MP3 или TXT.');}
 if(!Number.isFinite(start)||start<0||start>=audio.duration)throw Error('Начало фрагмента выходит за длину записи.');
 if(!Number.isInteger(length)||length<1||length>60)throw Error('Выбери длительность от 1 до 60 секунд.');
 const seconds=Math.min(length,audio.duration-start);
 const renderer=new Offline(1,Math.ceil(seconds*rate),rate);
 const src=renderer.createBufferSource();src.buffer=audio;src.connect(renderer.destination);src.start(0,start,seconds);
 return extractNotes((await renderer.startRendering()).getChannelData(0),rate);
}
$('soundChoice').onchange=()=>{$('customBox').hidden=$('soundChoice').value!=='custom';};
$('saveSound').onclick=async function(){
 this.disabled=true;
 try{
  const sound=$('soundChoice').value,data={cmd:'save',sound};
  if(sound==='custom'){
    const file=$('soundFile').files[0];
    const notes=file?await fromFile(file,Number($('startSec').value),Number($('clipSec').value)):$('notes').value.trim();
    if(notes)data.notes=notes;
    if(file&&!notes)throw Error('Пустой файл.');
  }
  if(await action('/api/sound',data)){ $('soundFile').value=''; $('notes').value=''; }
 }catch(e){notify(e.message,true);}finally{this.disabled=false;}
};
$('previewSound').onclick=e=>action('/api/sound',{cmd:'test'},e.currentTarget);
$('mute').onclick=e=>action('/api/sound',{cmd:'mute'},e.currentTarget);
$('calibrate').onclick=e=>action('/api/sound',{cmd:'calibrate'},e.currentTarget);

poll();setInterval(poll,1000);
</script></body></html>)WEGGUP";
