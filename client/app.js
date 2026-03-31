const WS_URL = 'wss://localhost:8080';
let ws = null;
let chart = null;
let currentUser = null;
let hasVoted = false;

const labels = ['C / C++', 'Python', 'JavaScript', 'Rust'];

function initChart() {
    const ctx = document.getElementById('pollChart').getContext('2d');
    chart = new Chart(ctx, {
        type: 'bar',
        data: {
            labels: labels,
            datasets: [{
                label: 'Votes',
                data: [0, 0, 0, 0],
                backgroundColor: [
                    'rgba(255, 99, 132, 0.6)',
                    'rgba(54, 162, 235, 0.6)',
                    'rgba(255, 206, 86, 0.6)',
                    'rgba(75, 192, 192, 0.6)'
                ],
                borderColor: [
                    'rgba(255, 99, 132, 1)',
                    'rgba(54, 162, 235, 1)',
                    'rgba(255, 206, 86, 1)',
                    'rgba(75, 192, 192, 1)'
                ],
                borderWidth: 1
            }]
        },
        options: {
            responsive: true,
            maintainAspectRatio: false,
            scales: {
                y: {
                    beginAtZero: true,
                    ticks: { stepSize: 1, color: '#aaa' },
                    grid: { color: 'rgba(255, 255, 255, 0.1)' }
                },
                x: {
                    ticks: { color: '#aaa' },
                    grid: { display: false }
                }
            },
            plugins: {
                legend: { display: false }
            }
        }
    });
}

function logMessage(msg) {
    const logList = document.getElementById('logList');
    const li = document.createElement('li');
    const time = new Date().toLocaleTimeString();
    li.innerHTML = `<span class="time">[${time}]</span> ${msg}`;
    logList.insertBefore(li, logList.firstChild);
    
    if (logList.children.length > 50) {
        logList.removeChild(logList.lastChild);
    }
}

function updateStatus(connected) {
    const statusEl = document.getElementById('status');
    if (connected) {
        statusEl.textContent = 'Connected';
        statusEl.className = 'status connected';
    } else {
        statusEl.textContent = 'Disconnected';
        statusEl.className = 'status disconnected';
        document.getElementById('pollOptions').style.display = 'none';
        document.getElementById('voteMessage').textContent = 'Cannot connect to server.';
        document.getElementById('voteMessage').style.display = 'block';
    }
}

function login() {
    const username = document.getElementById('usernameInput').value.trim();
    if (!username) return;
    
    currentUser = username;
    document.getElementById('authSection').style.display = 'none';
    
    connect();
}

function connect() {
    logMessage('Attempting to connect to ' + WS_URL);
    
    ws = new WebSocket(WS_URL);
    
    ws.onopen = () => {
        logMessage(`Connected. Authenticating as ${currentUser}...`);
        ws.send(`auth_token=${currentUser}`);
    };
    
    ws.onmessage = (event) => {
        try {
            const msg = JSON.parse(event.data);
            
            if (msg.type === 'auth') {
                if (msg.status === 'success') {
                    logMessage('Authentication successful.');
                    updateStatus(true);
                    if (!hasVoted) {
                        document.getElementById('pollOptions').style.display = 'flex';
                        document.getElementById('voteMessage').style.display = 'none';
                    }
                } else {
                    logMessage('Authentication failed.');
                    ws.close();
                }
            } else if (msg.type === 'update') {
                updateChart(msg.data);
                logMessage('Received real-time poll results update');
            }
        } catch (e) {
            console.error('Failed to parse message', e);
        }
    };

    ws.onclose = () => {
        logMessage('Connection closed.');
        updateStatus(false);
    };
    
    ws.onerror = (err) => {
        logMessage('WebSocket error occurred.');
        console.error('WS Error:', err);
    };
}

function castVote(optionIdx) {
    if (!ws || ws.readyState !== WebSocket.OPEN) {
        logMessage('Not connected.');
        return;
    }
    
    const payload = JSON.stringify({ type: 'vote', option: optionIdx, user: currentUser });
    ws.send(payload);
    logMessage(`Voted for option: ${labels[optionIdx]}`);
    
    hasVoted = true;
    document.getElementById('pollOptions').style.display = 'none';
    document.getElementById('voteMessage').textContent = 'Thank you for voting!';
    document.getElementById('voteMessage').style.display = 'block';
}

function updateChart(data) {
    if (!chart || !data || data.length < 4) return;
    
    chart.data.datasets[0].data = data;
    chart.update();
}

document.addEventListener('DOMContentLoaded', () => {
    initChart();
    document.getElementById('usernameInput').addEventListener('keypress', function (e) {
        if (e.key === 'Enter') login();
    });
});