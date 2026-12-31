// Puente entre Pawn (CEF) y la interfaz del HUD
(function () {
  // evita el modo demo del HUD (panel de pruebas y fondo falso)
  window.GetParentResourceName = () => 'kaze_hud';
  try {
    // en SA-MP no hay chat de voz; la municion es el total
    if (!localStorage.getItem('kaze_hud_settings'))
      localStorage.setItem('kaze_hud_settings', JSON.stringify({ blocks: { status: { voice: false }, weapon: { reserve: false } } }));
  } catch (e) {}

  const send = (action, data) => window.postMessage({ action, data }, '*');
  const decode = s => String(s).replace(/&#(\d+);/g, (_, n) => String.fromCharCode(+n));

  function hotbar(show, slots) {
    const bar = document.getElementById('hotbar');
    bar.hidden = !show;
    bar.textContent = '';
    slots.forEach((s, i) => {
      const cell = document.createElement('div');
      const key = document.createElement('b');
      key.textContent = i + 1;
      cell.appendChild(key);
      if (s.length) {
        const [name, model, amount, pct, held] = s;
        const img = new Image();
        img.src = 'https://gtastuff.namecdsl.xyz/thumbnails/' + model + '.png';
        img.alt = name;
        img.onerror = () => img.replaceWith(name);
        const count = document.createElement('span'), life = document.createElement('i');
        count.textContent = amount > 1 ? amount : '';
        life.style.width = pct + '%';
        if (held) cell.className = 'held';
        cell.append(img, count, life);
      }
      bar.appendChild(cell);
    });
  }

  // estado que ya enviaba hotbar.inc
  function onState(json) {
    const d = JSON.parse(json);
    send('visible', !!d.v);
    hotbar(!!d.v, d.s);
    const [health, hunger, thirst, injury] = d.st;
    send('status', { health: Math.max(0, Math.min(100, health)), hunger, thirst, stress: 0, stamina: 100, oxygen: 100 });
    document.getElementById('injury').textContent = !d.v ? '' :
      [[4, 'ABATIDO'], [1, 'SANGRANDO'], [2, 'PIERNA HERIDA']].filter(x => injury & x[0]).map(x => x[1]).join('  /  ');
  }

  // datos nuevos de hud_kaze.inc
  function onExtra(json) {
    const d = JSON.parse(json);
    send('status', { armor: d.ar });
    send('info', { id: d.id, time: d.t, players: d.pl, maxPlayers: d.max, cash: d.cash, bank: d.bank, dirty: 0,
      job: decode(d.job), grade: d.rank ? 'Rango ' + d.rank : '', onDuty: !!d.duty });
    send('weapon', d.w ? { show: true, weapon: d.w[0], name: d.w[0], clip: d.w[1], maxClip: d.w[1], ammo: 0 } : { show: false });
  }
  function onVehicle(json) {
    const d = JSON.parse(json);
    send('location', { heading: d.h, street: '', crossing: '', zone: 'San Andreas', postal: '' });
    if (!d.c) return send('vehicle', { show: false });
    const [kmh, fuel, engine, type, lights, locked] = d.c;
    // SA no informa marcha ni RPM: se calculan con la velocidad
    const gear = kmh < 2 ? 0 : Math.min(6, 1 + Math.floor(kmh / 35));
    const rpm = gear ? Math.min(1, 0.25 + ((kmh - (gear - 1) * 35) / 35) * 0.7) : 0.18;
    send('vehicle', { show: true, type, speed: kmh / 3.6, rpm, gear, fuel, engine, lights, locked: !!locked,
      seatbelt: false, cruise: false, indicators: { left: false, right: false } });
  }

  addEventListener('load', function connect() {
    const c = window.cef;
    if (!c || !c.on) return setTimeout(connect, 50);
    c.on('hud:state', onState);
    c.on('hud:extra', onExtra);
    c.on('hud:vehicle', onVehicle);
    setTimeout(() => c.emit('hud:ready'), 300); // espera a que la interfaz este montada
  });
})();
