let frames = []; let currentFrameIdx = 0; let currentPixels = new Array(64).fill('#000000');
const grid = document.getElementById('grid');
for (let i = 0; i < 64; i++) { let d = document.createElement('div'); d.className = 'pixel'; d.onclick = () => toggle(i); grid.appendChild(d); }

addFrame(); loadSavedAnims();

function toggle(i) { currentPixels[i] = currentPixels[i] == document.getElementById('paintColor').value ? '#000000' : document.getElementById('paintColor').value; render(); updateFrame(); }
function render() { [...grid.children].forEach((p, i) => p.style.backgroundColor = currentPixels[i]); }
function fillFrame() { currentPixels.fill(document.getElementById('paintColor').value); render(); updateFrame(); }
function clearFrame() { currentPixels.fill('#000000'); render(); updateFrame(); }
function updateFrame() { if (frames.length > 0) frames[currentFrameIdx] = [...currentPixels]; }
function addFrame() { if (frames.length >= 10) return; let newFrame = frames.length > 0 ? [...frames[frames.length - 1]] : new Array(64).fill('#000000'); frames.push(newFrame); loadFrame(frames.length - 1); renderFilmstrip(); }
function loadFrame(idx) { currentFrameIdx = idx; currentPixels = [...frames[idx]]; render(); renderFilmstrip(); }
function renderFilmstrip() { let bar = document.getElementById('frameBar'); bar.innerHTML = ''; frames.forEach((f, i) => { let d = document.createElement('div'); d.className = 'frame-dot ' + (i === currentFrameIdx ? 'active' : ''); d.innerText = i + 1; d.onclick = () => loadFrame(i); bar.appendChild(d); }); }

function setEffect(id) { fetch('/api/effect', { method: 'POST', body: JSON.stringify({ effect: id }) }); }
function setBrightness(v) { fetch('/api/brightness', { method: 'POST', body: JSON.stringify({ brightness: parseInt(v) }) }); }
function setSpeed(v) { fetch('/api/speed', { method: 'POST', body: JSON.stringify({ speed: parseInt(v) }) }); }
function setRot(r) { fetch('/api/rotation', { method: 'POST', body: JSON.stringify({ rotation: r }) }); }
function toggleAuto() { fetch('/api/auto', { method: 'POST', body: JSON.stringify({ enabled: true }) }); }

function updateClockSettings() {
    fetch('/api/clock-settings', {
        method: 'POST', body: JSON.stringify({
            timezone: parseFloat(document.getElementById('timezoneSelect').value),
            format12h: document.getElementById('formatToggle').checked,
            weekday: document.getElementById('weekdayToggle').checked,
            style: parseInt(document.getElementById('clockStyle').value),
            c1: document.getElementById('cColor1').value, c2: document.getElementById('cColor2').value
        })
    });
}

function playEditor() { fetch('/api/preview-anim', { method: 'POST', body: JSON.stringify({ frames: frames }) }); }
function saveAnim() { let name = document.getElementById('animName').value; if (!name) return alert('NAME REQUIRED'); fetch('/api/save-anim', { method: 'POST', body: JSON.stringify({ name: name, frames: frames }) }).then(() => { alert('Saved'); loadSavedAnims(); }); }

function loadSavedAnims() {
    fetch('/api/list-anims').then(r => r.json()).then(list => {
        const div = document.getElementById('savedList'); div.innerHTML = '';
        if (list.length > 0) document.getElementById('savedCard').style.display = 'block';
        list.forEach(anim => {
            let item = document.createElement('div'); item.className = 'saved-item';
            item.innerHTML = `<span>${anim}</span>`;
            let btn = document.createElement('button'); btn.innerText = 'PLAY';
            btn.onclick = () => fetch('/api/play-saved', { method: 'POST', body: JSON.stringify({ name: anim }) });
            item.appendChild(btn); div.appendChild(item);
        });
    });
}
