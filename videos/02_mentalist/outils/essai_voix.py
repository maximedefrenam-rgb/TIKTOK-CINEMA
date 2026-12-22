# 3 essais de voix ElevenLabs (un appel par voix, texte court)
import json,urllib.request,sys
TXT="Tu passes à la télé tous les soirs. Tu lis dans les pensées. Sur le mur de la chambre, quelqu'un a dessiné un smiley. En rouge. Ta femme et ta fille ne se réveilleront plus."
V={'1_raphael':'OKpKhTrwN6S16IfQTHzZ','2_corentin':'IHngRooVccHyPqB4uQkG','3_dorian':'vp2FCFmQCE4NzuQj9QNe'}
for n,v in V.items():
    b=json.dumps({"text":TXT,"model_id":"eleven_v3","language_code":"fr","voice_settings":{"stability":0.0,"similarity_boost":0.8}}).encode()
    r=urllib.request.Request(f"https://api.elevenlabs.io/v1/text-to-speech/{v}?output_format=mp3_44100_128",b,{"xi-api-key":"proxy-injected","Content-Type":"application/json"})
    open(n+'.mp3','wb').write(urllib.request.urlopen(r,timeout=300).read());print(n,'ok')
print(len(TXT),'caracteres par essai')
