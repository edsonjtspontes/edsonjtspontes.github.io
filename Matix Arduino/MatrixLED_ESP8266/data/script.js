// Estado da aplicação
let currentStatus = {
    effect: 0,
    brightness: 50,
    speed: 50,
    autoMode: true
};

// Elementos DOM
const effectButtons = document.querySelectorAll('.effect-btn');
const brightnessSlider = document.getElementById('brightnessSlider');
const brightnessValue = document.getElementById('brightnessValue');
const speedSlider = document.getElementById('speedSlider');
const speedValue = document.getElementById('speedValue');
const colorPicker = document.getElementById('colorPicker');
const applyColorBtn = document.getElementById('applyColorBtn');
const autoModeToggle = document.getElementById('autoModeToggle');
const autoModeText = document.getElementById('autoModeText');
const resetWifiBtn = document.getElementById('resetWifiBtn');
const statusText = document.getElementById('statusText');
const ipAddress = document.getElementById('ipAddress');

// Inicialização
document.addEventListener('DOMContentLoaded', () => {
    console.log('Matriz LED Controller iniciado');
    
    // Carregar status inicial
    loadStatus();
    
    // Event listeners
    setupEventListeners();
    
    // Atualizar status periodicamente
    setInterval(loadStatus, 5000);
});

// Configurar event listeners
function setupEventListeners() {
    // Botões de efeitos
    effectButtons.forEach(btn => {
        btn.addEventListener('click', () => {
            const effect = parseInt(btn.dataset.effect);
            changeEffect(effect);
            highlightButton(btn);
        });
    });
    
    // Slider de brilho
    brightnessSlider.addEventListener('input', debounce((e) => {
        const value = e.target.value;
        brightnessValue.textContent = value;
        changeBrightness(value);
    }, 300));
    
    // Slider de velocidade
    speedSlider.addEventListener('input', debounce((e) => {
        const value = e.target.value;
        speedValue.textContent = value;
        changeSpeed(value);
    }, 300));
    
    // Color picker
    applyColorBtn.addEventListener('click', () => {
        const color = colorPicker.value;
        applyCustomColor(color);
    });
    
    // Toggle modo automático
    autoModeToggle.addEventListener('change', (e) => {
        const enabled = e.target.checked;
        toggleAutoMode(enabled);
        autoModeText.textContent = enabled ? 'Ativado' : 'Desativado';
    });
    
    // Reset WiFi
    resetWifiBtn.addEventListener('click', () => {
        if (confirm('Tem certeza que deseja reconfigurar o WiFi? O ESP8266 irá reiniciar.')) {
            resetWiFi();
        }
    });
}

// Carregar status do ESP8266
async function loadStatus() {
    try {
        const response = await fetch('/api/status');
        const data = await response.json();
        
        currentStatus = data;
        
        // Atualizar UI
        brightnessSlider.value = data.brightness;
        brightnessValue.textContent = data.brightness;
        speedSlider.value = data.speed;
        speedValue.textContent = data.speed;
        autoModeToggle.checked = data.autoMode;
        autoModeText.textContent = data.autoMode ? 'Ativado' : 'Desativado';
        ipAddress.textContent = data.ip;
        
        // Destacar botão do efeito atual
        effectButtons.forEach((btn, index) => {
            if (parseInt(btn.dataset.effect) === data.effect) {
                highlightButton(btn);
            }
        });
        
        updateConnectionStatus(true);
    } catch (error) {
        console.error('Erro ao carregar status:', error);
        updateConnectionStatus(false);
    }
}

// Mudar efeito
async function changeEffect(effect) {
    try {
        const response = await fetch('/api/effect', {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ effect })
        });
        
        if (response.ok) {
            currentStatus.effect = effect;
            showFeedback('Efeito alterado!');
        }
    } catch (error) {
        console.error('Erro ao mudar efeito:', error);
        showFeedback('Erro ao mudar efeito', true);
    }
}

// Mudar brilho
async function changeBrightness(brightness) {
    try {
        const response = await fetch('/api/brightness', {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ brightness: parseInt(brightness) })
        });
        
        if (response.ok) {
            currentStatus.brightness = brightness;
        }
    } catch (error) {
        console.error('Erro ao mudar brilho:', error);
    }
}

// Mudar velocidade
async function changeSpeed(speed) {
    try {
        const response = await fetch('/api/speed', {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ speed: parseInt(speed) })
        });
        
        if (response.ok) {
            currentStatus.speed = speed;
        }
    } catch (error) {
        console.error('Erro ao mudar velocidade:', error);
    }
}

// Aplicar cor personalizada
async function applyCustomColor(hexColor) {
    // Converter hex para RGB
    const r = parseInt(hexColor.substr(1, 2), 16);
    const g = parseInt(hexColor.substr(3, 2), 16);
    const b = parseInt(hexColor.substr(5, 2), 16);
    
    try {
        const response = await fetch('/api/color', {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ r, g, b })
        });
        
        if (response.ok) {
            showFeedback('Cor aplicada!');
        }
    } catch (error) {
        console.error('Erro ao aplicar cor:', error);
        showFeedback('Erro ao aplicar cor', true);
    }
}

// Toggle modo automático
async function toggleAutoMode(enabled) {
    try {
        const response = await fetch('/api/auto', {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ enabled })
        });
        
        if (response.ok) {
            currentStatus.autoMode = enabled;
            showFeedback(enabled ? 'Modo automático ativado' : 'Modo automático desativado');
        }
    } catch (error) {
        console.error('Erro ao mudar modo automático:', error);
    }
}

// Reset WiFi
async function resetWiFi() {
    try {
        await fetch('/api/reset-wifi', {
            method: 'POST'
        });
        
        showFeedback('WiFi resetado! Conecte-se à rede MatrixLED-Setup');
        
        setTimeout(() => {
            statusText.textContent = 'Reiniciando...';
        }, 1000);
    } catch (error) {
        console.error('Erro ao resetar WiFi:', error);
    }
}

// Destacar botão ativo
function highlightButton(activeBtn) {
    effectButtons.forEach(btn => {
        btn.style.background = 'linear-gradient(135deg, var(--dark-light), var(--dark))';
        btn.style.borderColor = 'rgba(255, 255, 255, 0.1)';
    });
    
    activeBtn.style.background = 'linear-gradient(135deg, var(--primary-dark), var(--primary))';
    activeBtn.style.borderColor = 'var(--primary)';
}

// Atualizar status de conexão
function updateConnectionStatus(connected) {
    const statusDot = document.querySelector('.status-dot');
    
    if (connected) {
        statusText.textContent = 'Conectado';
        statusDot.style.background = 'var(--success)';
        statusDot.style.boxShadow = '0 0 10px var(--success)';
    } else {
        statusText.textContent = 'Desconectado';
        statusDot.style.background = 'var(--danger)';
        statusDot.style.boxShadow = '0 0 10px var(--danger)';
    }
}

// Mostrar feedback visual
function showFeedback(message, isError = false) {
    // Criar elemento de feedback
    const feedback = document.createElement('div');
    feedback.textContent = message;
    feedback.style.cssText = `
        position: fixed;
        top: 20px;
        right: 20px;
        padding: 15px 25px;
        background: ${isError ? 'var(--danger)' : 'var(--success)'};
        color: white;
        border-radius: 10px;
        box-shadow: 0 4px 15px rgba(0,0,0,0.3);
        z-index: 1000;
        animation: slideIn 0.3s ease;
        font-weight: 600;
    `;
    
    document.body.appendChild(feedback);
    
    // Remover após 3 segundos
    setTimeout(() => {
        feedback.style.animation = 'slideOut 0.3s ease';
        setTimeout(() => feedback.remove(), 300);
    }, 3000);
}

// Debounce para sliders
function debounce(func, wait) {
    let timeout;
    return function executedFunction(...args) {
        const later = () => {
            clearTimeout(timeout);
            func(...args);
        };
        clearTimeout(timeout);
        timeout = setTimeout(later, wait);
    };
}

// Adicionar animações CSS
const style = document.createElement('style');
style.textContent = `
    @keyframes slideIn {
        from {
            transform: translateX(400px);
            opacity: 0;
        }
        to {
            transform: translateX(0);
            opacity: 1;
        }
    }
    
    @keyframes slideOut {
        from {
            transform: translateX(0);
            opacity: 1;
        }
        to {
            transform: translateX(400px);
            opacity: 0;
        }
    }
`;
document.head.appendChild(style);
