import math, wave, array
from pathlib import Path
out=Path(__file__).parent/'app/src/main/assets'
out.mkdir(parents=True,exist_ok=True)
def save(name,rate,channels,samples):
    with wave.open(str(out/name),'wb') as w:
        w.setparams((channels,2,rate,0,'NONE','not compressed'))
        w.writeframes(array.array('h',samples).tobytes())
notes=((130.813,196,261.626,329.628),(110,164.814,220,261.626),(87.307,130.813,174.614,220),(98,146.832,196,293.665))
tau=6.283185307
def ambient():
    for i in range(22050*32):
        t=i/22050
        s=0
        for c in range(4):
            d=(t-c*8)%32
            if d>=12: continue
            env=math.sin(math.pi*d/12)**2
            for j,f in enumerate(notes[c]):
                s+=env*(math.sin(tau*f*d+.3*math.sin(tau*.13*d))+.22*math.sin(tau*2*f*d))*(1 if j==0 else .55)
        shimmer=.16*math.sin(tau*523.252*t)*(.5+.5*math.cos(tau*t/8))**8
        yield int(650*(s+shimmer))
        yield int(650*(s-shimmer))
save('ambient.wav',22050,2,ambient())
for j,f in enumerate((720,940,480)):
    def tone():
        for i in range(9600):
            t=i/48000
            env=min(1,t/.008)*math.exp(-t*(42 if j==0 else 22))
            yield int(2300*env*(math.sin(tau*f*t)+.27*math.sin(tau*f*1.5*t)))
    save(f'tone{j}.wav',48000,1,tone())
