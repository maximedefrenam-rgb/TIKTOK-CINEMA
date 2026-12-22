import json,re,sys
a=json.load(open(sys.argv[1]));c=a['characters'];s=a['character_start_times_seconds'];e=a['character_end_times_seconds']
t=''.join(c)
for m in re.finditer(r'[^.…:\n\]\[]+[.…:]',t):
    i,j=m.start(),m.end()-1
    while c[i] in ' \n.':i+=1
    if i<=j: print(f"{s[i]:6.2f}-{e[j]:6.2f}  {t[i:j+1]}")
