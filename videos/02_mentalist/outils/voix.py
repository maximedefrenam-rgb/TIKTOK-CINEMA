# Voix complete, un seul appel ElevenLabs (voix Raphael, eleven_v3, stabilite 0) + temps de chaque caractere
import json,urllib.request,base64
txt=open('texte_v3.txt').read().strip()
b=json.dumps({"text":txt,"model_id":"eleven_v3","language_code":"fr","voice_settings":{"stability":0.0,"similarity_boost":0.8}}).encode()
r=urllib.request.Request("https://api.elevenlabs.io/v1/text-to-speech/OKpKhTrwN6S16IfQTHzZ/with-timestamps?output_format=mp3_44100_128",b,{"xi-api-key":"proxy-injected","Content-Type":"application/json"})
d=json.load(urllib.request.urlopen(r,timeout=600))
open('voix.mp3','wb').write(base64.b64decode(d['audio_base64']));json.dump(d.get('alignment'),open('alignement.json','w'),ensure_ascii=False)
print('ok',len(txt),'caracteres')
