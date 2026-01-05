let tasks = [];
let completed = [];
let taskId = 1;

/* Add a new task */
function addTask() {
    const name = document.getElementById("task").value.trim();
    const d = parseInt(document.getElementById("deadline").value);
    const i = parseInt(document.getElementById("importance").value);
    const u = parseInt(document.getElementById("urgency").value);

    if (!name || isNaN(d) || isNaN(i) || isNaN(u)) {
        alert("Please fill all fields correctly");
        return;
    }

    // SAME PRIORITY FORMULA AS C BACKEND
    const priority = d + (i * 2) + u;

    tasks.push({
        id: taskId++,
        name: name,
        priority: priority,
        important: false
    });

    // Priority Queue behavior (min priority first)
    tasks.sort((a, b) => a.priority - b.priority);

    clearInputs();
    renderTasks();
}

/* Toggle star (important) */
function toggleImportant(id) {
    const task = tasks.find(t => t.id === id);
    if (task) {
        task.important = !task.important;
        renderTasks();
    }
}

/* Complete task using checkbox click */
function completeTaskById(id) {
    const index = tasks.findIndex(t => t.id === id);
    if (index === -1) return;

    const done = tasks.splice(index, 1)[0];
    completed.push(done);

    // Queue size limit (history)
    if (completed.length > 10) {
        completed.shift();
    }

    renderTasks();
    renderCompleted();
}

/* Render scheduled tasks */
function renderTasks() {
    const div = document.getElementById("taskList");
    div.innerHTML = "";

    tasks.forEach(task => {
        const row = document.createElement("div");
        row.className = "task";

        row.innerHTML = `
            <div class="task-left">
                <div class="checkbox" onclick="completeTaskById(${task.id})"></div>
                <div>
                    <div>${task.name}</div>
                    <small>Priority: ${task.priority}</small>
                </div>
            </div>
            <div class="star ${task.important ? "active" : ""}"
                 onclick="toggleImportant(${task.id})">★</div>
        `;

        div.appendChild(row);
    });
}

/* Render completed tasks */
function renderCompleted() {
    const div = document.getElementById("completedList");
    div.innerHTML = "";

    completed.forEach(task => {
        const row = document.createElement("div");
        row.className = "task";

        row.innerHTML = `
            <div class="task-left">
                <div class="checkbox done"></div>
                <div>${task.name}</div>
            </div>
        `;

        div.appendChild(row);
    });
}

/* Clear input fields */
function clearInputs() {
    document.getElementById("task").value = "";
    document.getElementById("deadline").value = "";
    document.getElementById("importance").value = "";
    document.getElementById("urgency").value = "";
}
