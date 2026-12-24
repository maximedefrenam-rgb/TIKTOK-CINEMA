# Voix des videos (depuis l episode 04) : Rudy - Storyteller (RVSvUPdGobWOTgnlXLRP), eleven_v3, stabilite 0, vitesse 1.1 : python3 voix2.py texte.txt sortie_sans_extension
import json,urllib.request,base64,sys
txt=open(sys.argv[1]).read().strip();out=sys.argv[2]
b=json.dumps({"text":txt,"model_id":"eleven_v3","language_code":"fr","voice_settings":{"stability":0.0,"similarity_boost":0.8,"speed":1.1}}).encode()
r=urllib.request.Request("https://api.elevenlabs.io/v1/text-to-speech/RVSvUPdGobWOTgnlXLRP/with-timestamps?output_format=mp3_44100_128",b,{"xi-api-key":"proxy-injected","Content-Type":"application/json"})
d=json.load(urllib.request.urlopen(r,timeout=600))
open(out+'.mp3','wb').write(base64.b64decode(d['audio_base64']));json.dump(d.get('alignment'),open(out+'.json','w'),ensure_ascii=False)
print('ok',len(txt),'caracteres')
