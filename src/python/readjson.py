import json
import sys
from pathlib import Path

p = Path(__file__).resolve() #获取当前文件的绝对路径
if sys.argv[1] == 'LogoSecond':
    Gen = p.parent.parent.parent #获取当前文件的根目录
    with open(Gen / 'config' / 'datas.json', 'r', encoding='utf-8') as f:
        data = json.load(f)
        StartLogoTime = data['StartLogoTime']
        print(StartLogoTime) #输出LogoSecond值
elif sys.argv[1] == 'IsUserDataEmpty':
    Gen = p.parent.parent.parent #获取当前文件的根目录
    with open(Gen / 'config' / 'datas.json', 'r', encoding='utf-8') as f:
        data = json.load(f)
        try:
            UserDataEmpty = data['UserData']
        except KeyError:
            print("null") #如果没有UserDataEmpty键，则输出null
        else:
            if UserDataEmpty["name"] is None or UserDataEmpty["password"] is None:
                print("null") #如果name或password键的值为null，则输出null，因为用户名或密码为空，说明没有用户数据
            else:
                print("has")
elif sys.argv[1] == 'Username':
    Gen = p.parent.parent.parent #获取当前文件的根目录
    with open(Gen / 'config' / 'datas.json', 'r', encoding='utf-8') as f:
        data = json.load(f)
    print(data['UserData']['name'])