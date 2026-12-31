// Puente entre la interfaz de ox_lib (pensada para FiveM) y omp-cef (open.mp).
// La interfaz no se modifica: recibe mensajes por postMessage y contesta con fetch.
(function () {
    'use strict';
    var cur = null;          // dialogo abierto: { seq, type }
    var lastKey = {};        // para no contar dos veces la misma tecla
    var ui = { cancel: 'Cancelar', close: 'Cerrar', confirm: 'Confirmar', more: 'Mas',
               settings: { locale: 'Idioma' }, open: 'Abrir' };

    window.invokeNative = function () {};
    window.GetParentResourceName = function () { return 'ox_lib'; };

    function post(action, data) { window.postMessage({ action: action, data: data }, '*'); }
    function emit() { if (window.cef) window.cef.emit.apply(window.cef, arguments); }
    function locale(extra) {
        var u = {};
        for (var k in ui) u[k] = ui[k];
        for (var j in extra) u[j] = extra[j];
        post('setLocale', { ui: u, language: 'es' });
    }
    function decode(s) {
        s = String(s).replace(/&#(\d+);/g, function (_, n) { return String.fromCharCode(+n); });
        try { return decodeURIComponent(escape(s)); } catch (e) { return s; }
    }
    function plain(s) { return s.replace(/\{[0-9A-Fa-f]{6}\}/g, ''); }
    // {RRGGBB} a HTML, escapando todo lo demas (los textos pueden traer nombres de jugadores)
    function rich(s) {
        var e = s.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;').replace(/([*_`\[\]#~])/g, '\\$1');
        var p = e.split(/\{([0-9A-Fa-f]{6})\}/), out = p[0];
        for (var i = 1; i < p.length; i += 2) out += '<span style="color:#' + p[i] + '">' + p[i + 1] + '</span>';
        return out.replace(/\\([*_`\[\]#~])/g, '$1').replace(/\n/g, '<br />');
    }

    function respond(ok, index, text) {
        if (!cur) return;
        var seq = cur.seq;
        cur = null;
        emit('dlg:response', seq, ok ? 1 : 0, index, text || '');
    }

    var realFetch = window.fetch ? window.fetch.bind(window) : null;
    window.fetch = function (url, opts) {
        var m = /^https:\/\/ox_lib\/(.+)$/.exec(String(url));
        if (!m) return realFetch(url, opts);
        var data = null, reply = 1;
        try { data = JSON.parse(opts && opts.body); } catch (e) {}
        switch (m[1]) {
            case 'getConfig': reply = { primaryColor: 'amber', primaryShade: 5 }; break;
            case 'init': setTimeout(function () { locale({}); ready(); }, 300); break;
            case 'closeAlert': respond(data === 'confirm', -1); break;
            case 'inputData': respond(!!data, -1, data && data[0] != null ? String(data[0]) : ''); break;
            case 'confirmSelected': respond(true, data[0]); break;
            case 'closeMenu': respond(false, 0); break;
        }
        return Promise.resolve(new Response(JSON.stringify(reply), { headers: { 'Content-Type': 'application/json' } }));
    };

    function closeAll() {
        post('closeAlertDialog');
        post('closeInputDialog');
        post('closeMenu');
    }

    // estilos de SA-MP: 0 mensaje, 1 texto, 2 lista, 3 clave, 4 tabla, 5 tabla con encabezado
    function show(seq, style, title, body, b1, b2) {
        closeAll();
        title = plain(decode(title)); body = decode(body); b1 = plain(decode(b1)); b2 = plain(decode(b2));
        setTimeout(function () {
            if (style === 0) {
                cur = { seq: seq, type: 'alert', at: Date.now() };
                post('sendAlert', { header: title, content: rich(body), centered: true, cancel: !!b2, labels: { confirm: b1, cancel: b2 || 'Cerrar' } });
            } else if (style === 1 || style === 3) {
                cur = { seq: seq, type: 'input', at: Date.now() };
                locale({ confirm: b1, cancel: b2 || 'Cancelar' });
                post('openDialog', { heading: title, rows: [{ type: 'input', label: plain(body), password: style === 3 }], options: { allowCancel: true } });
            } else {
                var lines = body.replace(/\n+$/, '').split('\n'), head = null;
                if (style === 5) head = plain(lines.shift()).split('\t');
                cur = { seq: seq, type: 'menu' };
                post('setMenu', {
                    position: 'top-left', canClose: true, title: title, startItemIndex: 0,
                    items: lines.map(function (line) {
                        var c = plain(line).split('\t'), item = { label: c[0] };
                        // las demas columnas van a la derecha, como valor de la fila
                        if (c.length > 1) {
                            item.values = [c.slice(1).join('  \u00b7  ')];
                            if (head) item.description = head.join(' / ');
                        }
                        return item;
                    })
                });
            }
        }, 60);
    }

    var KEYS = { 13: 'Enter', 27: 'Escape', 38: 'ArrowUp', 40: 'ArrowDown' };

    // mensajes y entradas de texto: Enter y Esc se resuelven aca (el menu usa los de ox_lib)
    function answer(key) {
        if (!cur || cur.type === 'menu' || (key !== 'Enter' && key !== 'Escape')) return false;
        if (Date.now() - cur.at < 200) return true;
        var input = document.querySelector('input');
        var value = input ? input.value : '';
        var ok = key === 'Enter';
        closeAll();
        respond(ok, -1, value);
        return true;
    }
    window.addEventListener('keydown', function (e) {
        if (!e.isTrusted) return;
        lastKey[e.key] = Date.now();
        if (cur && cur.type !== 'menu' && (e.key === 'Enter' || e.key === 'Escape')) {
            e.preventDefault();
            e.stopImmediatePropagation();
            if (!e.repeat) answer(e.key);
        }
    }, true);

    // teclas reenviadas por el servidor, por si la pagina no recibe el teclado
    function serverKey(code) {
        var key = KEYS[code];
        if (!cur || !key) return;
        setTimeout(function () {
            if (!cur || Date.now() - (lastKey[key] || 0) < 250 || answer(key)) return;
            var target = document.activeElement || document.body;
            target.dispatchEvent(new KeyboardEvent('keydown', { key: key, code: key, keyCode: code, bubbles: true }));
        }, 40);
    }

    // las filas con un solo valor no necesitan las flechas laterales "< 1/1 >"
    new MutationObserver(function () {
        var arrows = document.querySelectorAll('svg[data-icon="chevron-left"]');
        for (var i = 0; i < arrows.length; i++) {
            var group = arrows[i].parentNode;
            if (group.textContent === '1/1') group.style.display = 'none';
        }
    }).observe(document.documentElement, { childList: true, subtree: true });

    var sent = false, tries = 0;
    function ready() {
        if (sent) return;
        if (!(window.cef && window.cef.on)) { if (++tries < 100) setTimeout(ready, 50); return; }
        sent = true;
        window.cef.on('dlg:show', show);
        window.cef.on('dlg:hide', function () { cur = null; closeAll(); });
        window.cef.on('dlg:key', serverKey);
        window.cef.on('cef:escape_menu', function () { serverKey(27); });
        window.cef.on('ox:notify', function (title, text, type, ms) {
            post('notify', { title: decode(title), description: decode(text), type: type, duration: ms, position: 'top-right' });
        });
        window.cef.on('ox:textui', function (text) {
            if (text) post('textUi', { text: decode(text), position: 'right-center' });
            else post('textUiHide');
        });
        window.cef.on('ox:progress', function (label, ms) { post('progress', { label: decode(label), duration: ms }); });
        window.cef.on('ox:progresscancel', function () { post('progressCancel'); });
        emit('dlg:ready');
    }
})();
