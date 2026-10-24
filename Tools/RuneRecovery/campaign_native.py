"""Own a temporary REA server with task-local provider environment and no config edits."""
import json, os, pathlib, subprocess, time
ROOT=pathlib.Path(os.environ['RUNE_GAME_ROOT']).resolve()
OUT=pathlib.Path(os.environ.get('RUNE_ANALYSIS_DIR',ROOT/'analysis')).resolve()
OUT.mkdir(parents=True,exist_ok=True)

env=os.environ.copy()
env.setdefault('GHIDRA_INSTALL_DIR','/opt/homebrew/opt/ghidra/libexec')
env.setdefault('JAVA_HOME','/opt/homebrew/opt/openjdk@21/libexec/openjdk.jdk/Contents/Home')
log=(OUT/'campaign-native.log').open('w')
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
    targets={'execWaitForRelease':'0x10304525','execRelease':'0x10302f2c','execFindWaterLine':'0x103055f1','findWaterLine':'0x103056af','execPollSleep':'0x10305957','execSleep':'0x10303a21','execGetCollisionRadius':'0x10301da7','execGetTexture':'0x1030122b','ModelGetRenderBoundingBox':'0x103042af','ModelGetCollisionBoundingBox':'0x10304da4','execStopAllSound':'0x10304e58','execNearestNavPoint':'0x10304c5f','NearestNavPointBody':'0x103b1930','execTransformPoint':'0x10303e59','TransformPointBody':'0x103647c0','CanvasRoundScreen':'0x1040ac80'}
    for label,address in targets.items():
        result=call('analyze_function',dict(procedure=address))
        (OUT/f'Engine.{label}.json').write_text(json.dumps(result,indent=2))
        normalized=result.get('normalized_result',{})
        code=normalized.get('pseudocode','')
        (OUT/f'Engine.{label}.cpp').write_text('// Ghidra pseudocode, not buildable original source.\n'+code)
        print(label,address,result.get('evidence_id'),'pseudocode chars',len(code),flush=True)
    call('close_binary',dict(snapshot_path=str(OUT/f'Engine-campaign-native-{time.time_ns()}.snapshot.json')))
finally:
    # Close even if evidence export fails; never leave the owned target open.
    try: call('close_binary',{})
    except Exception: pass
    server.terminate()
    try:server.wait(timeout=15)
    except subprocess.TimeoutExpired:server.kill();server.wait()
    log.close()
