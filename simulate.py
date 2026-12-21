import argparse, json, random, time
from datetime import datetime, timezone

def reading(i, rng):
    return {"device_id":"motor-01", "temperature_c":round(rng.uniform(32,39) + (18 if i%12==11 else 0),2),
            "humidity_pct":round(rng.uniform(45,65),2), "timestamp":datetime.now(timezone.utc).isoformat()}

def main():
    import paho.mqtt.client as mqtt
    parser=argparse.ArgumentParser()
    parser.add_argument('--host',default='127.0.0.1'); parser.add_argument('--port',type=int,default=1883)
    parser.add_argument('--count',type=int,default=0,help='0 = continuous'); parser.add_argument('--interval',type=float,default=2)
    args=parser.parse_args()
    if args.count<0 or args.interval<=0: parser.error('count must be nonnegative and interval positive')
    client=mqtt.Client(mqtt.CallbackAPIVersion.VERSION2)
    client.connect(args.host,args.port,60); client.loop_start()
    rng=random.Random(42); i=0
    try:
        while args.count==0 or i<args.count:
            data=reading(i,rng); result=client.publish('factory/motor-01/telemetry',json.dumps(data),qos=1)
            result.wait_for_publish(timeout=5)
            if not result.is_published(): raise RuntimeError('MQTT publish timed out')
            print(data,flush=True); i+=1; time.sleep(args.interval)
    except KeyboardInterrupt: pass
    finally: client.disconnect(); client.loop_stop()

if __name__=='__main__': main()
