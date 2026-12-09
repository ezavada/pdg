#!/usr/bin/env python3
"""Generate PDG-owned, deterministic mono sound fixtures (no external recordings)."""
import math,random,struct,wave
from pathlib import Path
root=Path(__file__).resolve().parent.parent/'test/data/sound-tests'
root.mkdir(parents=True,exist_ok=True)
rate=48000
rng=random.Random(20261011)
def write(name,seconds,signal,channels=1):
    with wave.open(str(root/name),'wb') as output:
        output.setparams((channels,2,rate,0,'NONE','not compressed'))
        values=[]
        for n in range(round(seconds*rate)):
            t=n/rate
            for channel in range(channels):values.append(struct.pack('<h',round(max(-1,min(1,signal(t,channel)))*32767)))
        output.writeframes(b''.join(values))
def envelope(t,end):return min(1,t/.008)*min(1,max(0,(end-t)/.018))
write('tone-mono.wav',.3,lambda t,c:.35*math.sin(2*math.pi*440*t)*envelope(t,.3))
write('tone-stereo.wav',.3,lambda t,c:.35*math.sin(2*math.pi*(440 if c==0 else 330)*t)*envelope(t,.3),2)
write('firework-launch.wav',2.6,lambda t,c:envelope(t,2.6)*(.22*math.sin(2*math.pi*(620*t+35*t*t))+.09*math.sin(2*math.pi*1245*t)+.08*rng.uniform(-1,1)))
low=0
pops=[(.15+i*.071,rng.uniform(.08,.23)) for i in range(24)]
def boom(t,c):
    global low
    noise=rng.uniform(-1,1);low=.96*low+.04*noise
    body=(2.5*low+.22*math.sin(2*math.pi*52*t))*math.exp(-4*t)*min(1,t/.004)
    crackles=sum(a*noise*math.exp(-(t-start)*85) for start,a in pops if start<=t)
    return envelope(t,2.4)*(body+crackles)
write('firework-burst.wav',2.4,boom)
print(root)
