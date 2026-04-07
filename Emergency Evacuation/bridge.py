from flask import Flask, request, jsonify
import subprocess
import json

app = Flask(__name__)

@app.route("/run", methods=["POST","OPTIONS"])
def run():
    if request.method == "OPTIONS":
        response = app.make_response("")
        response.headers["Access-Control-Allow-Origin"] = "*"
        response.headers["Access-Control-Allow-Headers"] = "Content-Type"
        response.headers["Access-Control-Allow-Methods"] = "POST, OPTIONS"
        return response

    data = request.json
    start = str(data["start"])
    end   = str(data["end"])
    matrix = data["matrix"]

    result = subprocess.run(
        ["server.exe", start, end, matrix],
        capture_output=True,
        text=True
    )

    response = jsonify(json.loads(result.stdout))
    response.headers["Access-Control-Allow-Origin"] = "*"
    return response

app.run(port=9000)