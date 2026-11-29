import random
import time
import requests

URL = "http://localhost:5000/api/telemetria"

while True:
    dist = round(random.uniform(5.0, 80.0), 1)
    status = "FECHADO" if dist < 15.0 else "ABERTO"
    try:
        resp = requests.post(
            URL,
            json={"dispositivo": "SIMULADOR-01", "distancia_cm": dist, "status": status},
            timeout=3,
        )
        print(f"Simulado -> {dist} cm ({status}) | Status HTTP: {resp.status_code}")
    except requests.RequestException as exc:
        print(f"Falha ao enviar telemetria: {exc}")
    time.sleep(3)