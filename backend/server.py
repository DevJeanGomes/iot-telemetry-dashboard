from datetime import datetime
from flask import Flask, jsonify, render_template, request

app = Flask(__name__)
historico = []


@app.route("/")
def index():
    return render_template("index.html")


@app.route("/api/telemetria", methods=["POST"])
def receber_dados():
    dados = request.get_json(force=True)
    dados["timestamp"] = datetime.now().strftime("%H:%M:%S")
    historico.append(dados)
    if len(historico) > 20:
        historico.pop(0)
    return jsonify({"ok": True}), 201


@app.route("/api/dados", methods=["GET"])
def obter_dados():
    return jsonify(historico)


if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000, debug=True)