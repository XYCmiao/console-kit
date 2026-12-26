import sys
import json
import secrets
from pathlib import Path
import hashlib
p = Path(__file__).resolve() #获取绝对路径
Gen = p.parent.parent.parent
Data = {}
with open(Gen / 'temp' / 'userdata.b', 'r', encoding='utf-8') as f:
    username = f.readline().rstrip('\r\n')
    password = f.readline().rstrip('\r\n')
#print(username + password)
with open(Gen / 'config' / 'datas.json', 'r', encoding='utf-8') as f:
    Data = json.loads(f.read()) # json->dictionary

salt = Data["UserData"]["salt"]
Hash = hashlib.sha256((salt + password).encode("utf-8")).hexdigest()
if Hash == Data["UserData"]["password"] and username == Data["UserData"]["name"]:
    print("yes")
else:
    print("no")