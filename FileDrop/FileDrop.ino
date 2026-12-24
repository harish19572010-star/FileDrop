#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>

WebServer http(80);
WebSocketsServer ws(81);

const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>FileDrop</title>
<style>
body{background:#0a0a0f;color:#0ff;font-family:monospace;margin:0;padding:16px}
h1{text-shadow:0 0 8px #0ff;margin:0 0 12px}
.box{border:1px solid #0ff;border-radius:8px;padding:14px;margin-bottom:16px}
button,input{background:#0ff2;color:#0ff;border:1px solid #0ff;border-radius:6px;
padding:10px;font-family:inherit;width:100%;margin-top:8px;box-sizing:border-box}
a{color:#7fff7f;word-break:break-all}
progress{width:100%;margin-top:8px}
</style></head><body>
<h1>&gt; FILEDROP</h1>
<div class="box">
<div id="conn">connecting...</div>
<input type="file" id="f">
<button onclick="send()">SEND TO OTHER PHONE</button>
<progress id="sp" value="0" max="100"></progress>
</div>
<div class="box"><b>Received</b>
<progress id="rp" value="0" max="100"></progress>
<div id="inbox">nothing yet</div></div>
<script>
const CH=8192;
const ws=new WebSocket('ws://'+location.hostname+':81');
ws.binaryType='arraybuffer';
ws.onopen=()=>conn.textContent='connected';
ws.onclose=()=>conn.textContent='disconnected - reload page';

let meta=null,parts=[],got=0;
ws.onmessage=e=>{
 if(typeof e.data==='string'){
  const m=JSON.parse(e.data);
  if(m.t==='meta'){meta=m;parts=[];got=0;rp.value=0;}
  else if(m.t==='end'&&meta){
   const url=URL.createObjectURL(new Blob(parts));
   if(inbox.textContent==='nothing yet')inbox.innerHTML='';
   inbox.innerHTML+=`<div><a href="${url}" download="${meta.name}">${meta.name}</a></div>`;
   meta=null;parts=[];
  }
 }else if(meta){
  parts.push(e.data);got+=e.data.byteLength;
  rp.value=got/meta.size*100;
 }
};

async function send(){
 const file=f.files[0];if(!file||ws.readyState!==1)return;
 ws.send(JSON.stringify({t:'meta',name:file.name,size:file.size}));
 for(let o=0;o<file.size;o+=CH){
  while(ws.bufferedAmount>65536)await new Promise(r=>setTimeout(r,10));
  ws.send(await file.slice(o,o+CH).arrayBuffer());
  sp.value=(o+CH)/file.size*100;
 }
 ws.send(JSON.stringify({t:'end'}));
 sp.value=100;
}
</script></body></html>
)rawliteral";

// relay anything one phone sends to every other phone
void onWs(uint8_t num, WStype_t type, uint8_t* payload, size_t len) {
  if (type != WStype_TEXT && type != WStype_BIN) return;
  for (uint8_t i = 0; i < WEBSOCKETS_SERVER_CLIENT_MAX; i++) {
    if (i == num || !ws.clientIsConnected(i)) continue;
    if (type == WStype_TEXT) ws.sendTXT(i, payload, len);
    else ws.sendBIN(i, payload, len);
  }
}

void setup() {
  WiFi.mode(WIFI_AP);
  WiFi.softAP("FileDrop", "filedrop123");
  http.on("/", []() { http.send_P(200, "text/html", PAGE); });
  http.begin();
  ws.begin();
  ws.onEvent(onWs);
}

void loop() {
  http.handleClient();
  ws.loop();
}
