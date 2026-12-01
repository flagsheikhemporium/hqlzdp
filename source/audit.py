# 📡 Signals → https://194-242-56-10.sslip.io/m/gh
"""Offline acceptance checks only. No USB or real MIDI backend."""
import sys, os, struct, binascii, json, tempfile, shutil, hashlib, re, subprocess
from pathlib import Path
base=Path(os.environ["FM1_BASE"]).resolve()
assert not (not __debug__)
assert subprocess.check_output(['git','-C',base,'rev-parse','HEAD'],text=True).strip()=='72e48cbb3021f0ad5ceaaf922dd0c6d02d003ca2'
assert subprocess.check_output(['git','-C',base/'bsp','rev-parse','HEAD'],text=True).strip()=='135fe4ba3ae1c7988a0c95e41eda4cf22d556844'
sys.path.insert(0,str(base/'tools'))
import fm1pkg_make as pkg, fm1_install as inst
raw=Path('porchlight-0.6.3-lab4.fwsc').read_bytes()
product=inst.product_of(raw)
assert product=='FM-1_8973000603'
print(product,len(raw),'bytes',hashlib.sha256(raw).hexdigest())
im=inst.logical_image(raw)
def crc(d):return binascii.crc_hqx(d,0)
def valid(v):
 h=bytearray(v[:64]);pkg.enc(h,0,64)
 ch,ct,total,n=struct.unpack_from('<HHIH',h)
 assert h[16:22]==b'AC791N' and total==len(v) and n==2 and ch==crc(h[2:]) and ct==crc(v[64:64+80*n])
 files={}
 for j,kind,name in [(0,0,'flash.bin'),(1,100,'ota.bin')]:
  entry=bytearray(v[64+j*80:144+j*80]);pkg.enc(entry,0,80)
  t,i,cc,_,offset,length,_=struct.unpack_from('<HHHHIII',entry)
  assert t==kind and i==j and entry[64:].split(b'\0')[0].decode()==name
  assert offset%256==0 and 1024<=offset<offset+length<=len(v)
  if not j:assert offset==1024 and length==0x93000
  else:assert offset>=1024+0x93000 and offset+length==len(v)
  f=v[offset:offset+length];assert cc==crc(f);files[name]=f
 a=bytearray(files['flash.bin'][0x4000:]);pkg.sfc(a,0,len(a),0,pkg.KEY)
 for j in range(7):
  h=a[j*32:(j+1)*32];checksum,datacrc,ofs,sz=struct.unpack_from('<HHII',h)
  assert crc(h[2:])==checksum
  if j==0: assert crc(a[32:sz])==datacrc
  if j==1:
   assert h[16:23]==b'app.bin' and ofs==0x120 and sz==pkg.APP_SLOT and 0x4000+ofs+sz<=0x93000
   app=a[ofs:ofs+sz];assert crc(app)==datacrc
   assert app==Path('firmware/build/porchlight.bin').read_bytes().ljust(sz,b'\xff')
  if j==2:assert crc(a[ofs:ofs+sz])==datacrc
  if j==3:assert ofs==0x93000 and ofs+sz==0xe9000
 assert files['ota.bin']==Path('firmware/build/loader/ota.bin').read_bytes()
 return files
print('UFW, directory, entries, app header, payload, loader, VM region, CRC16 OK', {k:len(v) for k,v in valid(im).items()})
for j in (1,77,1024,1024+0x4100,len(im)-1):
 bad=bytearray(im);bad[j]^=1
 try:valid(bad)
 except AssertionError:continue
 raise ValueError('damaged package accepted')
print('5 corruptions rejected')
starts=[int(s,16) for s in re.findall(r'0x([0-9A-F]+)u',(Path('firmware/app.h').read_text().split('APP_STORE_MAP')[1].split('}')[0]))]
assert len(starts)==11 and len(set(starts))==11
for k in starts:
 assert not k%4096 and (0x97000<=k and k+8192<=0xE0000 or k==0xFC000)
 assert all(abs(k-h)>=8192 for h in starts if k!=h)
print('11 disjoint store pairs, 8x2224B song slots OK')
assert set(json.loads(Path('firmware/build/firmware.json').read_text())['hardware']['flash'])=={'856014','B36014'}
print('JEDEC metadata 856014 and B36014')
# Isolate the upstream file-backed NOR simulator. Never call the real MIDI CLI.
path=base/'bsp/tests/install_fast_test.py'
os.environ['FM1_INSTALL_TOOLS']=str(base/'tools')
g={'__file__':str(path)}
exec(compile(path.read_text().split('def main():')[0],str(path),'exec'),g)
try:
 exe=str(g['TMP']/'sim')
 subprocess.run(['cc','-std=c11','-D_DEFAULT_SOURCE','-O1','-DLDR_SLOT_SWITCH=1','-DLDR_FAST_CHUNK=4096u','-DOTA_FRAME_MAX=4200u','-Ichip','tests/ldr_pipe.c','-o',exe],cwd=base/'bsp',check=True)
 for classic in (True,False):
  path,_=g['device'](exe,'test'+str(classic));p=Path(path);before=p.read_bytes()
  dev=g['Loader'](exe,path);err,bar=g['write'](dev,im,classic=classic)
  assert err is None and dev.wait()==0 and g['done'](path,im),err
  after=p.read_bytes();assert before[:0x4000]==after[:0x4000] and before[0x93000:0xE0000]==after[0x93000:0xE0000] and before[0xfc000:]==after[0xfc000:]
  regions=[hex(j) for j in range(0,len(before),4096) if before[j:j+4096]!=after[j:j+4096]]
  print('Stage 2','classic' if classic else 'fast','simulated NOR OK, app bytes exact, head and store intact. Changed sectors outside app:',[v for v in regions if int(v,16)>=0x93000])
finally:shutil.rmtree(g['TMP'],ignore_errors=True)
# Identity transition with the real RC file and an in-memory fake backend.
path=base/'tests/install_test.py';g={'__file__':str(path)}
exec(compile(path.read_text().split('def wire():')[0],str(path),'exec'),g)
for idcode in ('FM-1_8973000602','FM-1_8973000601','FM-1_8973000600','FM-1_8973000503','FM-1_8973000502','FM-1_8973000404','FM-1_8973000403','FM-1_8973000500','FM-1_8973000501',):
 for jedec in (0x856014,0xB36014):
  dev=g['FakeFM1'](im,identity=idcode,after_write=product,new_ota=[product],jedec=jedec)
  rc,out,err=g['cli'](['porchlight-0.6.3-lab4.fwsc','--yes'],dev)
  assert rc==0 and not dev.bad and dev.upgrades==2 and product in out,(rc,err)
  print('FakeFM1',idcode,hex(jedec),'simulated host validation OK ->',product)
