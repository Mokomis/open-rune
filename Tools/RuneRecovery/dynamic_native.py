"""Own a temporary REA server with task-local provider environment and no config edits."""
import json, os, pathlib, subprocess
ROOT=pathlib.Path(os.environ['RUNE_GAME_ROOT']).resolve()
OUT=pathlib.Path(os.environ.get('RUNE_ANALYSIS_DIR',ROOT/'analysis')).resolve()
OUT.mkdir(parents=True,exist_ok=True)

env=os.environ.copy()
env.setdefault('GHIDRA_INSTALL_DIR','/opt/homebrew/opt/ghidra/libexec')
env.setdefault('JAVA_HOME','/opt/homebrew/opt/openjdk@21/libexec/openjdk.jdk/Contents/Home')
log=(OUT/'dynamic-native.log').open('w')
server=subprocess.Popen(['npx','-y','rea-agents@6.3.0','--mcp'],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=log,text=True,env=env)
counter=0
def rpc(method,params):
    global counter
    counter+=1
    server.stdin.write(json.dumps(dict(jsonrpc='2.0',id=counter,method=method,params=params))+'\n');server.stdin.flush()
    while True:
        line=server.stdout.readline()
        if not line: raise RuntimeError('REA server exited; see batch-native.log')
        try: msg=json.loads(line)
        except json.JSONDecodeError: continue
        if msg.get('id')==counter:
            if 'error' in msg: raise RuntimeError(msg['error'])
            return msg['result']
def call(name,args):
    result=rpc('tools/call',dict(name=name,arguments=args))
    if result.get('isError'): raise RuntimeError(result)
    for block in result.get('content',[]):
        if block.get('type')=='text':
            try:return json.loads(block['text'])
            except json.JSONDecodeError:pass
    return result
try:
    rpc('initialize',dict(protocolVersion='2024-11-05',capabilities={},clientInfo=dict(name='rune-local-analysis',version='1')))
    server.stdin.write(json.dumps(dict(jsonrpc='2.0',method='notifications/initialized'))+'\n');server.stdin.flush()
    names={t['name'] for t in rpc('tools/list',{})['tools']}
    assert {'open_binary','analyze_function','close_binary'} <= names
    call('open_binary',dict(path=str(ROOT/'System'/'Engine.dll'),provider_id='ghidra'))
    targets={'TickDynamicJoint':'0x103e1730','SetAnimFrame':'0x10302a0e','WorldToJoint':'0x10301938','LockDSkel':'0x10304b1f','InitializeDynamicSkeleton':'0x103df810','CalculateChildBones':'0x1030420a','ApplyDynamicPose':'0x103dfca0','DynamicPosition':'0x103ddec0','DynamicRotation':'0x103dde40','DynamicScale':'0x103de0d0'}
    for label,address in targets.items():
        result=call('analyze_function',dict(procedure=address))
        (OUT/f'Engine.{label}.json').write_text(json.dumps(result,indent=2))
        normalized=result.get('normalized_result',{})
        code=normalized.get('pseudocode','')
        (OUT/f'Engine.{label}.cpp').write_text('// Ghidra pseudocode, not buildable original source.\n'+code)
        print(label,address,result.get('evidence_id'),'pseudocode chars',len(code),flush=True)
    call('close_binary',dict(snapshot_path=str(OUT/'Engine-dynamic.snapshot.json')))
finally:
    server.terminate()
    try:server.wait(timeout=15)
    except subprocess.TimeoutExpired:server.kill();server.wait()
    log.close()
