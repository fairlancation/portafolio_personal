/* =============================================================
   Portafolio personal — estructura común del sitio
   Genera en todas las páginas: menú lateral por materia, barra superior
   con buscador, migas de pan, botón de copiar código y pie de página.

   Para agregar una página:
   1. Crea el archivo .html (copia una página existente como plantilla).
   2. Agrégala a NAV (menú) y, si quieres, a EXTRA_BUSQUEDA.
   ============================================================= */
(function () {
  'use strict';

  var AUTOR = 'Cristian Kaled Rodríguez Carrillo';
  var REPO = 'https://github.com/fairlancation/portafolio_personal';
  var PERFIL = 'https://github.com/fairlancation';

  // ---------- Menú (por materia) ----------
  var NAV = [
    { t: 'Inicio', u: 'index.html', d: 'Portada del portafolio', k: 'inicio portada materias' },
    { t: 'Sobre mí', u: 'sobre-mi.html', d: 'Biografía e intereses', k: 'biografia intereses habilidades' },
    {
      t: 'Lógica Matemática y Matemáticas Discretas', u: 'logica/index.html', d: 'Materia', k: 'logica discretas grafos',
      hijos: [
        { t: 'MDP: rutas en la Red de Metro', u: 'logica/mdp-red-de-metro.html', d: 'Proceso de Decisión de Markov sobre el Metro CDMX', k: 'mdp markov metro cdmx grafo networkx python iteracion de valores afluencia ruta' }
      ]
    },
    {
      t: 'Fundamentos de Programación', u: 'programacion/index.html', d: 'Materia', k: 'programacion c',
      hijos: [
        { t: 'Calculadora de la canasta básica', u: 'programacion/canasta-basica.html', d: 'Programa en C con estructuras y menús', k: 'c canasta basica struct presupuesto sedeco scanf validacion' }
      ]
    },
    { t: 'Pensamiento de Ingeniería', u: 'pensamiento/index.html', d: 'Materia', k: 'pensamiento ingenieria' },
    { t: 'Acreditaciones', u: 'acreditaciones.html', d: 'Akamai — Networking Fundamentals', k: 'akamai coursera certificado networking redes acreditacion' },
    { t: 'Contacto', u: 'contacto.html', d: 'Medios de contacto', k: 'contacto correo linkedin github' }
  ];

  var EXTRA_BUSQUEDA = [
    { t: 'Uso de IA', u: 'uso-ia.html', d: 'Declaración de uso de inteligencia artificial', k: 'ia inteligencia artificial claude' }
  ];

  var body = document.body;
  var raiz = body.getAttribute('data-raiz') || '';
  var actual = body.getAttribute('data-pagina') || 'index.html';
  var principal = document.querySelector('main');

  function url(u) { return raiz + u; }

  function el(etiqueta, atributos, hijos) {
    var nodo = document.createElement(etiqueta);
    if (atributos) {
      Object.keys(atributos).forEach(function (clave) {
        if (clave === 'texto') nodo.textContent = atributos[clave];
        else nodo.setAttribute(clave, atributos[clave]);
      });
    }
    (hijos || []).forEach(function (h) { if (h) nodo.appendChild(h); });
    return nodo;
  }

  function normalizar(s) {
    return (s || '').normalize('NFD').replace(/[̀-ͯ]/g, '').toLowerCase();
  }

  // ---------- Menú lateral ----------
  function crearEnlace(item) {
    var a = el('a', { href: url(item.u), texto: item.t });
    if (item.u === actual) { a.className = 'activo'; a.setAttribute('aria-current', 'page'); }
    return a;
  }

  var lista = el('ul');
  NAV.forEach(function (item) {
    var li = el('li');
    var fila = el('div', { 'class': 'nav__fila' }, [crearEnlace(item)]);
    li.appendChild(fila);

    if (item.hijos) {
      li.className = 'nav__materia';
      var sub = el('ul', { 'class': 'nav__hijos' });
      var contieneActual = item.u === actual;
      item.hijos.forEach(function (h) {
        if (h.u === actual) contieneActual = true;
        sub.appendChild(el('li', null, [crearEnlace(h)]));
      });
      var boton = el('button', { type: 'button', 'class': 'nav__abrir', 'aria-label': 'Mostrar u ocultar ' + item.t, texto: '▶' });
      boton.setAttribute('aria-expanded', contieneActual ? 'true' : 'false');
      if (contieneActual) li.classList.add('abierta');
      boton.addEventListener('click', function () {
        var abierta = li.classList.toggle('abierta');
        boton.setAttribute('aria-expanded', abierta ? 'true' : 'false');
      });
      fila.insertBefore(boton, fila.firstChild);
      li.appendChild(sub);
    }
    lista.appendChild(li);
  });
  lista.appendChild(el('li', null, [el('a', { href: PERFIL, target: '_blank', rel: 'noopener', 'class': 'nav__externo', texto: 'Perfil de GitHub' })]));

  var titulo = el('a', { href: url('index.html'), 'class': 'titulo-sitio' }, [
    el('span', { 'class': 'titulo-sitio__puntos', 'aria-hidden': 'true' }, [el('i'), el('i')]),
    el('span', { texto: 'Portafolio' })
  ]);

  var menu = el('aside', { 'class': 'menu-lateral', id: 'menu-lateral' }, [
    titulo,
    el('nav', { 'class': 'nav', 'aria-label': 'Menú principal' }, [lista]),
    el('div', { 'class': 'menu-lateral__pie', texto: 'Hecho con HTML, CSS y JavaScript' })
  ]);

  // ---------- Barra superior con buscador ----------
  var botonMenu = el('button', { type: 'button', 'class': 'boton-menu', 'aria-controls': 'menu-lateral', 'aria-expanded': 'false', texto: '☰ Menú' });
  botonMenu.addEventListener('click', function () {
    var abierto = body.classList.toggle('menu-abierto');
    botonMenu.setAttribute('aria-expanded', abierto ? 'true' : 'false');
  });

  var entrada = el('input', { type: 'search', placeholder: 'Buscar en el portafolio', 'aria-label': 'Buscar en el portafolio', autocomplete: 'off' });
  var resultados = el('ul', { 'class': 'buscador__resultados', hidden: '' });
  var buscador = el('div', { 'class': 'buscador', role: 'search' }, [entrada, resultados]);

  var indice = [];
  NAV.forEach(function (i) { indice.push(i); (i.hijos || []).forEach(function (h) { indice.push(h); }); });
  indice = indice.concat(EXTRA_BUSQUEDA);

  function buscar() {
    var q = normalizar(entrada.value.trim());
    resultados.innerHTML = '';
    if (!q) { resultados.hidden = true; return; }
    var palabras = q.split(/\s+/);
    var encontrados = indice.filter(function (i) {
      var texto = normalizar(i.t + ' ' + i.d + ' ' + i.k);
      return palabras.every(function (p) { return texto.indexOf(p) !== -1; });
    }).slice(0, 6);
    if (!encontrados.length) {
      resultados.appendChild(el('li', { 'class': 'buscador__vacio', texto: 'Sin resultados' }));
    }
    encontrados.forEach(function (i) {
      var a = el('a', { href: url(i.u) }, [document.createTextNode(i.t), el('small', { texto: i.d })]);
      resultados.appendChild(el('li', null, [a]));
    });
    resultados.hidden = false;
  }
  entrada.addEventListener('input', buscar);
  entrada.addEventListener('keydown', function (e) {
    if (e.key === 'Escape') { entrada.value = ''; buscar(); }
    if (e.key === 'Enter') { var primero = resultados.querySelector('a'); if (primero) window.location.href = primero.href; }
  });
  document.addEventListener('click', function (e) { if (!buscador.contains(e.target)) resultados.hidden = true; });

  var barra = el('header', { 'class': 'barra-superior' }, [
    botonMenu,
    buscador,
    el('a', { href: REPO, target: '_blank', rel: 'noopener', 'class': 'enlace-aux', texto: 'Repositorio en GitHub' })
  ]);

  // ---------- Pie de página ----------
  var fecha = new Date(document.lastModified);
  var textoFecha = isNaN(fecha) ? '' : fecha.toLocaleDateString('es-MX', { day: 'numeric', month: 'long', year: 'numeric' });
  var pie = el('footer', { 'class': 'pie' }, [
    el('p', null, [
      document.createTextNode('Copyright © ' + new Date().getFullYear() + ' ' + AUTOR + '. Código bajo licencia '),
      el('a', { href: REPO + '/blob/main/LICENSE', target: '_blank', rel: 'license noopener', texto: 'GPL-3.0' }),
      document.createTextNode('. '),
      el('a', { href: url('uso-ia.html'), texto: 'Uso de IA' })
    ]),
    textoFecha ? el('p', { 'class': 'pie__fecha', texto: 'Última actualización: ' + textoFecha }) : null
  ]);

  // ---------- Migas de pan (páginas dentro de una materia) ----------
  NAV.forEach(function (item) {
    (item.hijos || []).forEach(function (h) {
      if (h.u !== actual) return;
      var migas = el('ol', { 'class': 'migas', 'aria-label': 'Ruta de navegación' }, [
        el('li', null, [el('a', { href: url(item.u), texto: item.t })]),
        el('li', { texto: h.t })
      ]);
      principal.insertBefore(migas, principal.firstChild);
    });
  });

  // ---------- Bloques de código: etiqueta y botón de copiar ----------
  principal.querySelectorAll('pre').forEach(function (pre) {
    var caja = el('div', { 'class': 'codigo' });
    pre.parentNode.insertBefore(caja, pre);
    caja.appendChild(pre);
    var lenguaje = pre.getAttribute('data-lenguaje');
    if (lenguaje) caja.appendChild(el('span', { 'class': 'codigo__etiqueta', texto: lenguaje }));
    var copiar = el('button', { type: 'button', 'class': 'codigo__copiar', texto: 'Copiar' });
    copiar.addEventListener('click', function () {
      var texto = pre.innerText;
      var listo = function () { copiar.textContent = '¡Copiado!'; setTimeout(function () { copiar.textContent = 'Copiar'; }, 1500); };
      if (navigator.clipboard) navigator.clipboard.writeText(texto).then(listo);
    });
    caja.appendChild(copiar);
  });

  // ---------- Tablas con desplazamiento horizontal en móvil ----------
  principal.querySelectorAll('table').forEach(function (tabla) {
    var caja = el('div', { 'class': 'tabla' });
    tabla.parentNode.insertBefore(caja, tabla);
    caja.appendChild(tabla);
  });

  // ---------- Montaje final ----------
  principal.id = principal.id || 'contenido';
  principal.appendChild(el('a', { href: '#contenido', 'class': 'volver-arriba', texto: '↑ Volver arriba' }));
  var area = el('div', { 'class': 'area-principal' });
  principal.parentNode.insertBefore(area, principal);
  area.appendChild(barra);
  area.appendChild(principal);
  area.appendChild(pie);
  body.insertBefore(menu, body.firstChild);
  body.insertBefore(el('a', { href: '#contenido', 'class': 'saltar', texto: 'Saltar al contenido' }), body.firstChild);

  menu.addEventListener('click', function (e) {
    if (e.target.tagName === 'A') body.classList.remove('menu-abierto');
  });
})();
