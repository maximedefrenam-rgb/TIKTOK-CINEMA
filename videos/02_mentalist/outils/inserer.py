# Insere les phrases ajoutees (brut_ajouts) dans la voix brute v5 -> brut_v6.mp3 + brut_v6.json (alignement fusionne)
import json,re,subprocess,numpy as np,scipy.io.wavfile as w
sr=44100
def load(b):return np.frombuffer(subprocess.run(['ffmpeg','-v','error','-i',b+'.mp3','-f','f32le','-ac','1','-ar',str(sr),'-'],capture_output=True).stdout,np.float32)
def sil(b):
    o=subprocess.run(['ffmpeg','-hide_banner','-i',b+'.mp3','-af','silencedetect=n=-33dB:d=0.15','-f','null','-'],capture_output=True,text=True).stderr
    return list(zip([float(v) for v in re.findall(r'silence_start: ([0-9.]+)',o)],[float(v) for v in re.findall(r'silence_end: ([0-9.]+)',o)]))
X=load('brut_v5');A=load('brut_ajouts')*10**(-2.4/20)
ja=json.load(open('brut_v5.json'));jb=json.load(open('brut_ajouts.json'))
# morceaux des ajouts (decoupes sur les grands silences)
seg_b=[(0.12,5.45),(6.0,9.85),(10.45,13.62),(14.55,16.85)]
txt_b=jb['characters'];tb=''.join(txt_b)
cut_b=[tb.index('Depuis'),tb.index('[confident'),tb.index('[ominous'),tb.index('[whispers'),len(tb)]
# points d'insertion dans v5 : milieu du silence qui suit chaque phrase
ta=''.join(ja['characters']);S=sil('brut_v5')
after=['regardes.','arme.','même.','habitudes.']
outA=[];chars=[];st=[];en=[];T=0;pos=0;cpos=0
for k,ph in enumerate(after):
    ci=ta.index(ph)+len(ph);te=ja['character_end_times_seconds'][ci-2]
    s0,s1=min(S,key=lambda q:abs(q[0]-te) if q[0]>te-.4 else 99);mid=(s0+s1)/2
    # morceau v5 jusqu'a mid
    a0=pos;outA.append(X[int(a0*sr):int(mid*sr)])
    for i in range(cpos,ci):chars.append(ja['characters'][i]);st.append(ja['character_start_times_seconds'][i]-a0+T);en.append(ja['character_end_times_seconds'][i]-a0+T)
    T+=mid-a0;pos=mid;cpos=ci
    outA.append(np.zeros(int(.12*sr),np.float32));T+=.12
    b0,b1=seg_b[k];outA.append(A[int(b0*sr):int(b1*sr)])
    chars.append(' ');st.append(T);en.append(T)
    for i in range(cut_b[k],cut_b[k+1]):chars.append(txt_b[i]);st.append(jb['character_start_times_seconds'][i]-b0+T);en.append(jb['character_end_times_seconds'][i]-b0+T)
    T+=b1-b0;outA.append(np.zeros(int(.12*sr),np.float32));T+=.12
    print(ph,'insere a',round(mid,2))
outA.append(X[int(pos*sr):])
for i in range(cpos,len(ja['characters'])):chars.append(ja['characters'][i]);st.append(ja['character_start_times_seconds'][i]-pos+T);en.append(ja['character_end_times_seconds'][i]-pos+T)
y=np.concatenate(outA);w.write('brut_v6.wav',sr,(np.clip(y,-1,1)*32767).astype(np.int16))
subprocess.run(['ffmpeg','-v','error','-y','-i','brut_v6.wav','-b:a','192k','brut_v6.mp3'],check=True)
json.dump({'characters':chars,'character_start_times_seconds':st,'character_end_times_seconds':en},open('brut_v6.json','w'),ensure_ascii=False)
print('duree brute',round(len(y)/sr,2))
