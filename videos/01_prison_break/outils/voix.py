# Genere la voix en un seul appel ElevenLabs (avec timestamps) : python3 -I voix.py MODELE  (dans son/)
import json,sys,base64,urllib.request
M=sys.argv[1];txt=open('texte.txt').read().strip()
vs={'eleven_v3':dict(stability=0.0,similarity_boost=0.8,use_speaker_boost=True),
    'eleven_multilingual_v2':dict(stability=0.25,similarity_boost=0.8,style=0.75,use_speaker_boost=True,speed=1.08)}[M]
body=json.dumps(dict(text=txt,model_id=M,voice_settings=vs,language_code='fr')).encode()
r=urllib.request.Request('https://api.elevenlabs.io/v1/text-to-speech/hMjIo2SEq2gVKLxs2VoP/with-timestamps?output_format=mp3_44100_192',body,{'xi-api-key':'proxy-injected','Content-Type':'application/json'})
try:d=json.load(urllib.request.urlopen(r,timeout=300))
except urllib.error.HTTPError as e:print('ERREUR',e.code,e.read()[:400]);sys.exit(1)
open('voix.mp3','wb').write(base64.b64decode(d['audio_base64']))
json.dump(d['alignment'],open('alignement.json','w'),ensure_ascii=False);print('ok',M,len(txt),'caracteres')
