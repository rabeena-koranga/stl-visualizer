from flask import Flask, jsonify
from flask_cors import CORS
import subprocess
import json

app = Flask(__name__)
CORS(app)

# ================= HELPER FUNCTION =================
def run_c_program(arg=None):
    try:
        cmd = ["./stl_app"]
        if arg:
            cmd.append(arg)

        result = subprocess.run(
            cmd,
            capture_output=True,
            text=True
        )

        output = result.stdout.strip()

        # Try parsing JSON
        try:
            return json.loads(output)
        except:
            return None

    except Exception as e:
        return {"error": str(e)}

# ================= HEALTH CHECK =================
@app.route("/")
def home():
    return jsonify({
        "status": "Backend running",
        "message": "STL Visualizer API connected to C engine 🚀"
    })

# ================= VECTOR =================
@app.route("/vector")
def vector():
    data = run_c_program("vector")

    # ✅ If C gives usable data
    if data and "vector" in data:
        arr = data["vector"]

        # Convert to operations (for animation)
        ops = []
        for val in arr:
            ops.append({"type": "push", "value": val})

        return jsonify({"operations": ops})

    # 🔁 fallback (hardcoded safe)
    return jsonify({
        "operations": [
            {"type": "push", "value": 10},
            {"type": "push", "value": 20},
            {"type": "push", "value": 30},
            {"type": "insert", "index": 1, "value": 99},
            {"type": "erase", "index": 2},
            {"type": "pop"}
        ]
    })

# ================= STACK =================
@app.route("/stack")
def stack():
    data = run_c_program("stack")

    if data and "stack" in data:
        ops = []
        for val in data["stack"]:
            ops.append({"type": "push", "value": val})
        return jsonify({"operations": ops})

    return jsonify({
        "operations": [
            {"type": "push", "value": 5},
            {"type": "push", "value": 10},
            {"type": "push", "value": 15},
            {"type": "pop"},
            {"type": "push", "value": 20}
        ]
    })

# ================= SORTING =================
@app.route("/sorting")
def sorting():
    data = run_c_program("sorting")

    if data and "sorted" in data:
        return jsonify({"array": data["sorted"]})

    return jsonify({
        "array": [5, 2, 8, 1, 3]
    })

# ================= GRAPH =================
@app.route("/graph")
def graph():
    data = run_c_program("graph")

    if data and "nodes" in data:
        return jsonify(data)

    return jsonify({
        "nodes": [0, 1, 2, 3, 4],
        "edges": [
            [0, 1],
            [0, 2],
            [1, 3],
            [2, 3],
            [3, 4]
        ]
    })

# ================= DIJKSTRA =================
@app.route("/dijkstra")
def dijkstra():
    data = run_c_program("dijkstra")

    # ⚠️ your C does not return full data yet
    if data and "nodes" in data:
        return jsonify(data)

    return jsonify({
        "nodes": [0, 1, 2, 3, 4],
        "edges": [
            {"u": 0, "v": 1, "w": 4},
            {"u": 0, "v": 2, "w": 1},
            {"u": 2, "v": 1, "w": 2},
            {"u": 1, "v": 3, "w": 1},
            {"u": 2, "v": 3, "w": 5},
            {"u": 3, "v": 4, "w": 3}
        ],
        "start": 0
    })

# ================= OPTIONAL ROUTES =================
@app.route("/queue")
def queue():
    return jsonify({"message": "Queue visualization coming soon"})

@app.route("/set")
def set_ds():
    return jsonify({"message": "Set visualization coming soon"})

@app.route("/hashmap")
def hashmap():
    return jsonify({"message": "HashMap visualization coming soon"})

@app.route("/tree")
def tree():
    return jsonify({"message": "Tree visualization coming soon"})

# ================= RUN SERVER =================
if __name__ == "__main__":
    app.run(debug=True)
