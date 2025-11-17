from fastapi import FastAPI, WebSocket, WebSocketDisconnect
from fastapi.staticfiles import StaticFiles
from fastapi.responses import FileResponse
import asyncio
import socket
import json

# --- Config (must match ESP32 & network) ---
ESP_IP = "192.168.1.50"     # ESP32 IP address
ESP_LED_PORT = 6000         # Must match UDP_LED_PORT
DHT_LISTEN_PORT = 6001      # Must match UDP_DHT_TARGET_PORT where ESP sends DHT data

# UDP socket for sending LED commands
udp_send_sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

# UDP socket for receiving DHT data
udp_recv_sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
udp_recv_sock.bind(("0.0.0.0", DHT_LISTEN_PORT))
udp_recv_sock.setblocking(False)

app = FastAPI()
app.mount("/static", StaticFiles(directory="static"), name="static")

# Store WebSocket clients
clients = set()


@app.get("/")
async def root():
    return FileResponse("static/index.html")


@app.websocket("/ws")
async def websocket_endpoint(websocket: WebSocket):
    await websocket.accept()
    clients.add(websocket)
    try:
        while True:
            data = await websocket.receive_text()
            # Expect JSON { "type": "led", "value": true/false }
            try:
                msg = json.loads(data)
                if msg.get("type") == "led":
                    value = bool(msg.get("value"))
                    state = '1' if value else '0'
                    cmd = f"LED:{state}".encode("utf-8")
                    udp_send_sock.sendto(cmd, (ESP_IP, ESP_LED_PORT))
            except Exception:
                # Ignore malformed messages
                pass
    except WebSocketDisconnect:
        clients.discard(websocket)
    except Exception:
        clients.discard(websocket)


async def dht_udp_listener():
    loop = asyncio.get_running_loop()
    while True:
        try:
            # Non-blocking recvfrom through loop.run_in_executor
            data, addr = await loop.run_in_executor(None, udp_recv_sock.recvfrom, 1024)
            text = data.decode("utf-8").strip()
            # Expect "DHT:temp,hum"
            if text.startswith("DHT:"):
                payload = text[4:]
                try:
                    t_str, h_str = payload.split(",")
                    temp = float(t_str)
                    hum = float(h_str)
                except Exception:
                    continue

                # Broadcast to all WebSocket clients
                msg = json.dumps({
                    "type": "dht",
                    "temperature": temp,
                    "humidity": hum
                })
                dead_clients = set()
                for ws in clients:
                    try:
                        await ws.send_text(msg)
                    except Exception:
                        dead_clients.add(ws)
                for ws in dead_clients:
                    clients.discard(ws)
        except Exception:
            await asyncio.sleep(0.1)


@app.on_event("startup")
async def startup_event():
    asyncio.create_task(dht_udp_listener())
