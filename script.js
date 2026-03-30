// ================= CONFIG =================
const API = "http://127.0.0.1:5000";
const visualizer = document.getElementById("visualizer");

// ================= UTIL =================
function sleep(ms) {
    return new Promise(res => setTimeout(res, ms));
}

function clearUI() {
    visualizer.innerHTML = "<p class='placeholder'>Loading...</p>";
}

function updateStatus(text) {
    const el = document.getElementById("statusText");
    if (el) el.innerText = text;
}

// ================= FETCH =================
async function fetchData(endpoint) {
    try {
        updateStatus("⏳ Loading...");
        const res = await fetch(`${API}${endpoint}`);
        if (!res.ok) throw new Error("Server error");
        return await res.json();
    } catch (err) {
        updateStatus("❌ Error: " + err.message);
        return null;
    }
}

// ================= VECTOR =================
async function runVector() {
    updateStatus("Running Vector...");
    clearUI();

    const data = await fetchData("/vector");
    if (!data) return;

    let arr = [];

    for (let op of data.operations || []) {
        if (op.type === "push") arr.push(op.value);
        else if (op.type === "insert") arr.splice(op.index, 0, op.value);
        else if (op.type === "erase") arr.splice(op.index, 1);
        else if (op.type === "pop") arr.pop();

        renderBoxes(arr);
        await sleep(400);
    }

    updateStatus("✅ Vector Completed");
}

// ================= STACK =================
async function runStack() {
    updateStatus("Running Stack...");
    clearUI();

    const data = await fetchData("/stack");
    if (!data) return;

    let stack = [];

    for (let op of data.operations || []) {
        if (op.type === "push") stack.push(op.value);
        else if (op.type === "pop") stack.pop();

        renderBoxes([...stack].reverse());
        await sleep(400);
    }

    updateStatus("✅ Stack Completed");
}

// ================= QUEUE =================
async function runQueue() {
    updateStatus("Running Queue...");
    clearUI();

    let queue = [];

    for (let i = 1; i <= 5; i++) {
        queue.push(i);
        renderBoxes(queue);
        await sleep(400);
    }

    for (let i = 0; i < 2; i++) {
        queue.shift();
        renderBoxes(queue);
        await sleep(400);
    }

    updateStatus("✅ Queue Completed");
}

// ================= SET =================
async function runSet() {
    updateStatus("Running Set...");
    clearUI();

    let set = new Set();
    let values = [10, 20, 30, 20, 40];

    for (let v of values) {
        set.add(v);
        renderBoxes([...set]);
        await sleep(400);
    }

    updateStatus("✅ Set Completed");
}

// ================= SORTING =================
async function runSorting() {
    updateStatus("Sorting...");
    clearUI();

    const data = await fetchData("/sorting");
    if (!data) return;

    let arr = [...data.array];

    for (let i = 0; i < arr.length; i++) {
        for (let j = 0; j < arr.length - i - 1; j++) {

            renderBars(arr, j, j + 1);

            if (arr[j] > arr[j + 1]) {
                await sleep(150);
                [arr[j], arr[j + 1]] = [arr[j + 1], arr[j]];
            }

            await sleep(150);
        }
    }

    renderBars(arr);
    updateStatus("✅ Sorting Completed");
}

// ================= GRAPH =================
function getCircularPositions(n) {
    let pos = {};
    let radius = 180;
    let cx = 350;
    let cy = 250;

    for (let i = 0; i < n; i++) {
        let angle = (2 * Math.PI * i) / n;
        pos[i] = {
            x: cx + radius * Math.cos(angle),
            y: cy + radius * Math.sin(angle)
        };
    }

    return pos;
}

function drawGraph(nodes, edges) {
    clearUI();

    const container = document.createElement("div");
    container.className = "graph-container";

    let nodePos = getCircularPositions(nodes.length);

    edges.forEach(e => {
        let u = e.u ?? e[0];
        let v = e.v ?? e[1];

        let x1 = nodePos[u].x;
        let y1 = nodePos[u].y;
        let x2 = nodePos[v].x;
        let y2 = nodePos[v].y;

        let len = Math.hypot(x2 - x1, y2 - y1);
        let ang = Math.atan2(y2 - y1, x2 - x1) * 180 / Math.PI;

        let line = document.createElement("div");
        line.className = "line";
        line.id = `edge-${u}-${v}`;

        line.style.width = len + "px";
        line.style.left = x1 + "px";
        line.style.top = y1 + "px";
        line.style.transform = `rotate(${ang}deg)`;

        container.appendChild(line);
    });

    nodes.forEach(n => {
        let node = document.createElement("div");
        node.id = "node-" + n;
        node.className = "node";
        node.innerText = n;

        node.style.left = nodePos[n].x + "px";
        node.style.top = nodePos[n].y + "px";

        container.appendChild(node);
    });

    visualizer.appendChild(container);
}

// ================= NODE + EDGE =================
function highlightNode(n, type = "active") {
    const node = document.getElementById("node-" + n);
    if (!node) return;

    node.classList.remove("active", "visited", "final");
    node.classList.add(type);
}

function highlightEdge(u, v, color = "yellow") {
    const edge =
        document.getElementById(`edge-${u}-${v}`) ||
        document.getElementById(`edge-${v}-${u}`);

    if (edge) {
        edge.style.background = color;
        edge.style.height = "4px";
    }
}

// ================= BFS =================
async function runGraph() {
    updateStatus("Running BFS...");
    const data = await fetchData("/graph");
    if (!data) return;

    drawGraph(data.nodes, data.edges);

    let visited = new Set();
    let queue = [0];

    while (queue.length) {
        let u = queue.shift();
        if (visited.has(u)) continue;

        visited.add(u);
        highlightNode(u, "active");
        await sleep(400);

        highlightNode(u, "visited");

        data.edges.forEach(([a, b]) => {
            if (a === u && !visited.has(b)) queue.push(b);
            if (b === u && !visited.has(a)) queue.push(a);
        });
    }

    updateStatus("✅ BFS Completed");
}

// ================= DFS =================
async function runDFS() {
    updateStatus("Running DFS...");
    const data = await fetchData("/graph");
    if (!data) return;

    drawGraph(data.nodes, data.edges);

    let visited = new Set();

    async function dfs(u) {
        if (visited.has(u)) return;

        visited.add(u);
        highlightNode(u, "active");
        await sleep(400);

        highlightNode(u, "visited");

        for (let [a, b] of data.edges) {
            if (a === u) await dfs(b);
            if (b === u) await dfs(a);
        }
    }

    await dfs(0);
    updateStatus("✅ DFS Completed");
}

// ================= DIJKSTRA (🔥 FINAL) =================
async function runDijkstra() {
    updateStatus("⚡ Running Dijkstra...");
    const data = await fetchData("/dijkstra");

    if (!data || !data.nodes || !data.edges) {
        visualizer.innerHTML = "<p>Dijkstra data not available</p>";
        return;
    }

    drawGraph(data.nodes, data.edges);

    let dist = {}, visited = {}, parent = {};

    data.nodes.forEach(n => {
        dist[n] = Infinity;
        visited[n] = false;
        parent[n] = null;
    });

    let start = data.start ?? data.nodes[0];
    dist[start] = 0;

    for (let i = 0; i < data.nodes.length; i++) {
        let u = null;
        let min = Infinity;

        data.nodes.forEach(n => {
            if (!visited[n] && dist[n] < min) {
                min = dist[n];
                u = n;
            }
        });

        if (u === null) break;

        visited[u] = true;
        highlightNode(u, "active");
        await sleep(600);

        for (let e of data.edges) {
            let v = null;
            let w = e.w ?? e[2];

            if (e.u === u || e[0] === u) v = e.v ?? e[1];
            else if (e.v === u || e[1] === u) v = e.u ?? e[0];

            if (v !== null && !visited[v]) {
                highlightEdge(u, v, "yellow");

                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                }

                await sleep(300);
            }
        }

        highlightNode(u, "visited");
        updateDistances(dist);
    }

    // 🔥 shortest path animation
    let target = data.target ?? data.nodes[data.nodes.length - 1];
    let path = [];

    let temp = target;
    while (temp !== null) {
        path.push(temp);
        temp = parent[temp];
    }

    path.reverse();

    for (let i = 0; i < path.length; i++) {
        highlightNode(path[i], "final");

        if (i > 0) {
            highlightEdge(path[i - 1], path[i], "red");
        }

        await sleep(500);
    }

    updateStatus("✅ Shortest Path Highlighted 🔥");
}

// ================= HELPERS =================
function renderBoxes(arr) {
    clearUI();

    arr.forEach((v, i) => {
        let box = document.createElement("div");
        box.className = "stack-box";
        box.innerText = v;

        box.style.animation = "fadeIn 0.3s ease";
        box.style.animationDelay = `${i * 0.1}s`;

        visualizer.appendChild(box);
    });
}

function renderBars(arr, i = -1, j = -1) {
    clearUI();

    arr.forEach((v, idx) => {
        let bar = document.createElement("div");
        bar.className = "bar";
        bar.style.height = v * 25 + "px";

        if (idx === i || idx === j) {
            bar.style.background = "yellow";
        }

        visualizer.appendChild(bar);
    });
}

function updateDistances(dist) {
    for (let key in dist) {
        let val = dist[key] === Infinity ? "∞" : dist[key];
        const node = document.getElementById("node-" + key);
        if (node) node.innerText = `${key} (${val})`;
    }
}