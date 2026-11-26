/**
 * TOÁN 11 TRỰC QUAN - LƯỢNG GIÁC CHƯƠNG I
 * Tối giản - Đen Trắng - Dễ hiểu - Tương tác cao
 */

(function () {
  'use strict';

  // State Management
  const state = {
    angleDeg: 60, // Current angle in degrees (-720 to 720)
    isDragging: false,
    showProjections: true,
    showTanCot: false,
    showSpecialAngles: true,
    isDark: false,
    clockAngle: 60 // 2 o'clock corresponds to 60 deg from 12 or 30 deg on math circle
  };

  // DOM Elements
  const trigCanvas = document.getElementById('trigCanvas');
  const ctx = trigCanvas ? trigCanvas.getContext('2d') : null;
  const angleRange = document.getElementById('angleRange');
  const liveAnglePill = document.getElementById('liveAnglePill');
  const btnAngleInc = document.getElementById('btnAngleInc');
  const btnAngleDec = document.getElementById('btnAngleDec');
  const btnAngleReset = document.getElementById('btnAngleReset');

  // Values display
  const dispDeg = document.getElementById('dispDeg');
  const dispRad = document.getElementById('dispRad');
  const dispCoord = document.getElementById('dispCoord');
  const quadrantBadge = document.getElementById('quadrantBadge');
  const valCos = document.getElementById('valCos');
  const valSin = document.getElementById('valSin');
  const valTan = document.getElementById('valTan');
  const valCot = document.getElementById('valCot');
  const exactCos = document.getElementById('exactCos');
  const exactSin = document.getElementById('exactSin');
  const exactTan = document.getElementById('exactTan');
  const exactCot = document.getElementById('exactCot');

  // View Toggles
  const showProjectionsCheck = document.getElementById('showProjections');
  const showTanCotCheck = document.getElementById('showTanCot');
  const showSpecialAnglesCheck = document.getElementById('showSpecialAngles');

  // Special Angles Quick Snap Buttons
  const snapButtons = document.querySelectorAll('.snap-btn');

  // Tabs
  const navTabs = document.querySelectorAll('.nav-tab');
  const tabPanes = document.querySelectorAll('.tab-pane');

  // Theme Toggle
  const themeToggle = document.getElementById('themeToggle');

  // ==========================================================================
  // MATHEMATICAL UTILITIES & SPECIAL ANGLES TABLE
  // ==========================================================================

  // Map of canonical angles (0 to 360) to exact representations
  const SPECIAL_VALS = {
    0:   { sin: '0', cos: '1', tan: '0', cot: '|| (ko xđ)', rad: '0' },
    30:  { sin: '1/2', cos: '\\frac{\\sqrt{3}}{2}', tan: '\\frac{\\sqrt{3}}{3}', cot: '\\sqrt{3}', rad: '\\frac{\\pi}{6}' },
    45:  { sin: '\\frac{\\sqrt{2}}{2}', cos: '\\frac{\\sqrt{2}}{2}', tan: '1', cot: '1', rad: '\\frac{\\pi}{4}' },
    60:  { sin: '\\frac{\\sqrt{3}}{2}', cos: '1/2', tan: '\\sqrt{3}', cot: '\\frac{\\sqrt{3}}{3}', rad: '\\frac{\\pi}{3}' },
    90:  { sin: '1', cos: '0', tan: '|| (ko xđ)', cot: '0', rad: '\\frac{\\pi}{2}' },
    120: { sin: '\\frac{\\sqrt{3}}{2}', cos: '-1/2', tan: '-\\sqrt{3}', cot: '-\\frac{\\sqrt{3}}{3}', rad: '\\frac{2\\pi}{3}' },
    135: { sin: '\\frac{\\sqrt{2}}{2}', cos: '-\\frac{\\sqrt{2}}{2}', tan: '-1', cot: '-1', rad: '\\frac{3\\pi}{4}' },
    150: { sin: '1/2', cos: '-\\frac{\\sqrt{3}}{2}', tan: '-\\frac{\\sqrt{3}}{3}', cot: '-\\sqrt{3}', rad: '\\frac{5\\pi}{6}' },
    180: { sin: '0', cos: '-1', tan: '0', cot: '|| (ko xđ)', rad: '\\pi' },
    210: { sin: '-1/2', cos: '-\\frac{\\sqrt{3}}{2}', tan: '\\frac{\\sqrt{3}}{3}', cot: '\\sqrt{3}', rad: '\\frac{7\\pi}{6}' },
    225: { sin: '-\\frac{\\sqrt{2}}{2}', cos: '-\\frac{\\sqrt{2}}{2}', tan: '1', cot: '1', rad: '\\frac{5\\pi}{4}' },
    240: { sin: '-\\frac{\\sqrt{3}}{2}', cos: '-1/2', tan: '\\sqrt{3}', cot: '\\frac{\\sqrt{3}}{3}', rad: '\\frac{4\\pi}{3}' },
    270: { sin: '-1', cos: '0', tan: '|| (ko xđ)', cot: '0', rad: '\\frac{3\\pi}{2}' },
    300: { sin: '-\\frac{\\sqrt{3}}{2}', cos: '1/2', tan: '-\\sqrt{3}', cot: '-\\frac{\\sqrt{3}}{3}', rad: '\\frac{5\\pi}{3}' },
    315: { sin: '-\\frac{\\sqrt{2}}{2}', cos: '\\frac{\\sqrt{2}}{2}', tan: '-1', cot: '-1', rad: '\\frac{7\\pi}{4}' },
    330: { sin: '-1/2', cos: '\\frac{\\sqrt{3}}{2}', tan: '-\\frac{\\sqrt{3}}{3}', cot: '-\\sqrt{3}', rad: '\\frac{11\\pi}{6}' },
    360: { sin: '0', cos: '1', tan: '0', cot: '|| (ko xđ)', rad: '2\\pi' }
  };

  function gcd(a, b) {
    a = Math.abs(a);
    b = Math.abs(b);
    while (b) {
      const t = b;
      b = a % b;
      a = t;
    }
    return a;
  }

  function degToPiFraction(deg) {
    deg = Math.round(deg);
    if (deg === 0) return '0';
    const sign = deg < 0 ? '-' : '';
    const num = Math.abs(deg);
    const den = 180;
    const g = gcd(num, den);
    const reducedNum = num / g;
    const reducedDen = den / g;

    if (reducedDen === 1) {
      return reducedNum === 1 ? `${sign}\\pi` : `${sign}${reducedNum}\\pi`;
    }
    if (reducedNum === 1) {
      return `${sign}\\frac{\\pi}{${reducedDen}}`;
    }
    return `${sign}\\frac{${reducedNum}\\pi}{${reducedDen}}`;
  }

  // ==========================================================================
  // INITIALIZATION & TAB SWITCHING
  // ==========================================================================

  function init() {
    initTabs();
    initTheme();
    initCanvasEvents();
    initSliderEvents();
    initSpecialAnglesGrid();
    initClockSim();
    initTurnsCanvas();
    initRadianDefVisual();
    initConverter();
    initQuiz();

    updateCircleVisuals();
    renderMath();
  }

  function renderMath() {
    if (window.renderMathInElement) {
      window.renderMathInElement(document.body, {
        delimiters: [
          { left: '\\[', right: '\\]', display: true },
          { left: '\\(', right: '\\)', display: false }
        ],
        ignoredTags: ["script", "noscript", "style", "textarea", "pre"],
        throwOnError: false
      });
    }
  }
  window.renderMath = renderMath;
  window.addEventListener('load', renderMath);

  function initTabs() {
    navTabs.forEach(tab => {
      tab.addEventListener('click', () => {
        const targetId = tab.getAttribute('data-tab');
        navTabs.forEach(t => t.classList.remove('active'));
        tabPanes.forEach(p => p.classList.remove('active'));

        tab.classList.add('active');
        const targetPane = document.getElementById(targetId);
        if (targetPane) targetPane.classList.add('active');

        // If circle tab is selected, trigger canvas resize/draw
        if (targetId === 'circle-tab') {
          resizeCanvas();
          updateCircleVisuals();
        } else if (targetId === 'angle-tab') {
          drawTurnsCanvas(360);
        } else if (targetId === 'radian-tab') {
          updateRadianDefSvg(1.0);
        }
        renderMath();
      });
    });
  }

  function initTheme() {
    // Detect system dark mode preference
    const prefersDark = window.matchMedia('(prefers-color-scheme: dark)').matches;
    if (prefersDark) {
      state.isDark = true;
      document.body.classList.remove('theme-light');
      document.body.classList.add('theme-dark');
    }

    themeToggle.addEventListener('click', () => {
      state.isDark = !state.isDark;
      if (state.isDark) {
        document.body.classList.remove('theme-light');
        document.body.classList.add('theme-dark');
      } else {
        document.body.classList.remove('theme-dark');
        document.body.classList.add('theme-light');
      }
      updateCircleVisuals();
      drawTurnsCanvas(currentTurnDeg);
      updateRadianDefSvg(parseFloat(document.getElementById('radDefSlider').value || 1.0));
    });
  }

  // ==========================================================================
  // TAB 1: UNIT CIRCLE INTERACTION & CANVAS ENGINE
  // ==========================================================================

  function resizeCanvas() {
    if (!trigCanvas) return;
    const rect = trigCanvas.parentElement.getBoundingClientRect();
    const dpr = window.devicePixelRatio || 1;
    const size = Math.min(rect.width, 540);
    trigCanvas.width = size * dpr;
    trigCanvas.height = size * dpr;
    ctx.scale(dpr, dpr);
  }

  function setAngle(deg, updateSlider = true) {
    state.angleDeg = Math.round(deg);
    if (state.angleDeg > 720) state.angleDeg = 720;
    if (state.angleDeg < -720) state.angleDeg = -720;

    if (updateSlider && angleRange) {
      angleRange.value = state.angleDeg;
    }

    updateCircleVisuals();
  }

  function initSliderEvents() {
    if (angleRange) {
      angleRange.addEventListener('input', (e) => {
        setAngle(parseFloat(e.target.value), false);
      });
    }

    if (btnAngleInc) {
      btnAngleInc.addEventListener('click', () => {
        setAngle(state.angleDeg + 15);
      });
    }

    if (btnAngleDec) {
      btnAngleDec.addEventListener('click', () => {
        setAngle(state.angleDeg - 15);
      });
    }

    if (btnAngleReset) {
      btnAngleReset.addEventListener('click', () => {
        setAngle(0);
      });
    }

    if (showProjectionsCheck) {
      showProjectionsCheck.addEventListener('change', (e) => {
        state.showProjections = e.target.checked;
        drawUnitCircle();
      });
    }

    if (showTanCotCheck) {
      showTanCotCheck.addEventListener('change', (e) => {
        state.showTanCot = e.target.checked;
        drawUnitCircle();
      });
    }

    if (showSpecialAnglesCheck) {
      showSpecialAnglesCheck.addEventListener('change', (e) => {
        state.showSpecialAngles = e.target.checked;
        drawUnitCircle();
      });
    }

    // Snap buttons
    snapButtons.forEach(btn => {
      btn.addEventListener('click', () => {
        const val = parseFloat(btn.getAttribute('data-angle'));
        snapButtons.forEach(b => b.classList.remove('active'));
        btn.classList.add('active');
        setAngle(val);
      });
    });
  }

  function initCanvasEvents() {
    if (!trigCanvas) return;

    window.addEventListener('resize', () => {
      resizeCanvas();
      drawUnitCircle();
    });
    resizeCanvas();

    function getAngleFromPointer(e) {
      const rect = trigCanvas.getBoundingClientRect();
      const clientX = e.touches ? e.touches[0].clientX : e.clientX;
      const clientY = e.touches ? e.touches[0].clientY : e.clientY;
      const x = clientX - rect.left;
      const y = clientY - rect.top;

      const centerX = rect.width / 2;
      const centerY = rect.height / 2;

      const dx = x - centerX;
      const dy = centerY - y; // standard Cartesian y (upward is positive)

      let rad = Math.atan2(dy, dx);
      let deg = rad * (180 / Math.PI);
      if (deg < 0) deg += 360;

      // Snap to closest 5 degrees for convenience if close
      const nearest5 = Math.round(deg / 5) * 5;
      if (Math.abs(deg - nearest5) < 2) deg = nearest5;

      return deg;
    }

    function onPointerDown(e) {
      state.isDragging = true;
      const deg = getAngleFromPointer(e);
      setAngle(deg);
    }

    function onPointerMove(e) {
      if (!state.isDragging) return;
      e.preventDefault();
      const deg = getAngleFromPointer(e);
      setAngle(deg);
    }

    function onPointerUp() {
      state.isDragging = false;
    }

    trigCanvas.addEventListener('mousedown', onPointerDown);
    window.addEventListener('mousemove', onPointerMove);
    window.addEventListener('mouseup', onPointerUp);

    trigCanvas.addEventListener('touchstart', onPointerDown, { passive: false });
    window.addEventListener('touchmove', onPointerMove, { passive: false });
    window.addEventListener('touchend', onPointerUp);
  }

  function updateCircleVisuals() {
    const deg = state.angleDeg;
    const rad = deg * (Math.PI / 180);

    // Compute canonical angle (0 to 360)
    let canonDeg = Math.round(deg % 360);
    if (canonDeg < 0) canonDeg += 360;

    // Trig values
    const cosVal = Math.cos(rad);
    const sinVal = Math.sin(rad);
    const tanVal = Math.abs(cosVal) < 1e-7 ? null : Math.tan(rad);
    const cotVal = Math.abs(sinVal) < 1e-7 ? null : 1 / Math.tan(rad);

    // Update pill
    if (liveAnglePill) {
      liveAnglePill.textContent = `${deg}°`;
    }

    // Update Angle Summaries
    if (dispDeg) dispDeg.textContent = `${deg}°`;
    if (dispRad) {
      dispRad.innerHTML = `\\(${degToPiFraction(deg)}\\text{ rad}\\)`;
    }
    if (dispCoord) {
      dispCoord.textContent = `(${cosVal.toFixed(2)}; ${sinVal.toFixed(2)})`;
    }

    // Determine Quadrant
    let quadText = 'Gốc toạ độ / Trục';
    if (canonDeg > 0 && canonDeg < 90) quadText = 'Góc phần tư I';
    else if (canonDeg > 90 && canonDeg < 180) quadText = 'Góc phần tư II';
    else if (canonDeg > 180 && canonDeg < 270) quadText = 'Góc phần tư III';
    else if (canonDeg > 270 && canonDeg < 360) quadText = 'Góc phần tư IV';
    else if (canonDeg === 0 || canonDeg === 360) quadText = 'Trục hoành dương (Điểm A)';
    else if (canonDeg === 90) quadText = 'Trục tung dương (Điểm B)';
    else if (canonDeg === 180) quadText = 'Trục hoành âm (Điểm A\')';
    else if (canonDeg === 270) quadText = 'Trục tung âm (Điểm B\')';

    if (quadrantBadge) quadrantBadge.textContent = quadText;

    // Numeric Displays
    if (valCos) valCos.textContent = (Math.abs(cosVal) < 1e-5 ? 0 : cosVal).toFixed(4);
    if (valSin) valSin.textContent = (Math.abs(sinVal) < 1e-5 ? 0 : sinVal).toFixed(4);
    if (valTan) valTan.textContent = tanVal === null ? 'Không xđ' : (Math.abs(tanVal) < 1e-5 ? 0 : tanVal).toFixed(4);
    if (valCot) valCot.textContent = cotVal === null ? 'Không xđ' : (Math.abs(cotVal) < 1e-5 ? 0 : cotVal).toFixed(4);

    // Exact Values Check
    const spec = SPECIAL_VALS[canonDeg];
    if (spec) {
      if (exactCos) exactCos.innerHTML = `Bằng \\(${spec.cos}\\)`;
      if (exactSin) exactSin.innerHTML = `Bằng \\(${spec.sin}\\)`;
      if (exactTan) exactTan.innerHTML = spec.tan.includes('ko xđ') ? 'Không xác định' : `Bằng \\(${spec.tan}\\)`;
      if (exactCot) exactCot.innerHTML = spec.cot.includes('ko xđ') ? 'Không xác định' : `Bằng \\(${spec.cot}\\)`;
    } else {
      if (exactCos) exactCos.innerHTML = `\\(x_M\\)`;
      if (exactSin) exactSin.innerHTML = `\\(y_M\\)`;
      if (exactTan) exactTan.innerHTML = `\\(\\frac{\\sin}{\\cos}\\)`;
      if (exactCot) exactCot.innerHTML = `\\(\\frac{\\cos}{\\sin}\\)`;
    }

    // Snap buttons active state
    snapButtons.forEach(btn => {
      const val = parseFloat(btn.getAttribute('data-angle'));
      if (val === deg) btn.classList.add('active');
      else btn.classList.remove('active');
    });

    drawUnitCircle();
    renderMath();
  }

  // Draw the entire interactive circle on canvas
  function drawUnitCircle() {
    if (!ctx || !trigCanvas) return;

    const rect = trigCanvas.getBoundingClientRect();
    const width = rect.width;
    const height = rect.height;
    if (width === 0 || height === 0) return;

    ctx.clearRect(0, 0, width, height);

    const centerX = width / 2;
    const centerY = height / 2;
    const radius = Math.min(centerX, centerY) * 0.72; // scale factor

    const isDark = state.isDark;
    const colorAxis = isDark ? '#f4f4f5' : '#09090b';
    const colorGrid = isDark ? '#27272a' : '#e5e7eb';
    const colorMuted = isDark ? '#71717a' : '#9ca3af';
    const colorBg = isDark ? '#121215' : '#ffffff';

    // 1. Draw Grid Lines (light crosshairs)
    ctx.lineWidth = 1;
    ctx.strokeStyle = colorGrid;
    ctx.setLineDash([4, 4]);
    ctx.beginPath();
    // quadrant 1 and -1 grid
    ctx.rect(centerX - radius, centerY - radius, radius * 2, radius * 2);
    ctx.stroke();
    ctx.setLineDash([]);

    // 2. Draw Unit Circle
    ctx.lineWidth = 2;
    ctx.strokeStyle = colorAxis;
    ctx.beginPath();
    ctx.arc(centerX, centerY, radius, 0, Math.PI * 2);
    ctx.stroke();

    // 3. Draw Coordinate Axes Ox, Oy
    ctx.lineWidth = 1.5;
    ctx.strokeStyle = colorAxis;

    // Ox
    ctx.beginPath();
    ctx.moveTo(20, centerY);
    ctx.lineTo(width - 20, centerY);
    ctx.stroke();

    // Arrow Ox
    drawArrow(ctx, width - 20, centerY, 'right', colorAxis);

    // Oy
    ctx.beginPath();
    ctx.moveTo(centerX, height - 20);
    ctx.lineTo(centerX, 20);
    ctx.stroke();

    // Arrow Oy
    drawArrow(ctx, centerX, 20, 'up', colorAxis);

    // Label Axes & Points A, B, A', B', O
    ctx.fillStyle = colorAxis;
    ctx.font = '600 13px Inter, sans-serif';
    ctx.fillText('x (cos)', width - 50, centerY + 18);
    ctx.fillText('y (sin)', centerX + 10, 24);
    ctx.fillText('O', centerX - 14, centerY + 16);

    // Point A(1, 0)
    ctx.fillText('A(1;0)', centerX + radius + 6, centerY + 16);
    // Point A'(-1, 0)
    ctx.fillText('A\'(-1;0)', centerX - radius - 52, centerY + 16);
    // Point B(0, 1)
    ctx.fillText('B(0;1)', centerX + 8, centerY - radius - 6);
    // Point B'(0, -1)
    ctx.fillText('B\'(0;-1)', centerX + 8, centerY + radius + 16);

    // Ticks at 1 and -1
    ctx.lineWidth = 1.5;
    ctx.beginPath();
    // 1 on x
    ctx.moveTo(centerX + radius, centerY - 4);
    ctx.lineTo(centerX + radius, centerY + 4);
    // -1 on x
    ctx.moveTo(centerX - radius, centerY - 4);
    ctx.lineTo(centerX - radius, centerY + 4);
    // 1 on y
    ctx.moveTo(centerX - 4, centerY - radius);
    ctx.lineTo(centerX + 4, centerY - radius);
    // -1 on y
    ctx.moveTo(centerX - 4, centerY + radius);
    ctx.lineTo(centerX + 4, centerY + radius);
    ctx.stroke();

    // 4. Special angles reference dots if enabled
    if (state.showSpecialAngles) {
      const angles = [30, 45, 60, 120, 135, 150, 210, 225, 240, 300, 315, 330];
      ctx.fillStyle = colorMuted;
      angles.forEach(deg => {
        const r = deg * (Math.PI / 180);
        const px = centerX + radius * Math.cos(r);
        const py = centerY - radius * Math.sin(r);
        ctx.beginPath();
        ctx.arc(px, py, 2.5, 0, Math.PI * 2);
        ctx.fill();
      });
    }

    // 5. Tangent & Cotangent Axes (if enabled)
    if (state.showTanCot) {
      // Tangent axis: vertical line x = 1 (through A)
      const xTan = centerX + radius;
      ctx.strokeStyle = colorMuted;
      ctx.lineWidth = 1;
      ctx.setLineDash([3, 3]);
      ctx.beginPath();
      ctx.moveTo(xTan, 10);
      ctx.lineTo(xTan, height - 10);
      ctx.stroke();
      ctx.fillStyle = colorMuted;
      ctx.fillText('Trục tan', xTan + 4, 30);

      // Cotangent axis: horizontal line y = 1 (through B)
      const yCot = centerY - radius;
      ctx.beginPath();
      ctx.moveTo(10, yCot);
      ctx.lineTo(width - 10, yCot);
      ctx.stroke();
      ctx.fillText('Trục cot', 20, yCot - 8);
      ctx.setLineDash([]);
    }

    // 6. Current Point M and terminal ray Ov
    const deg = state.angleDeg;
    const rad = deg * (Math.PI / 180);
    const cosVal = Math.cos(rad);
    const sinVal = Math.sin(rad);

    const mx = centerX + radius * cosVal;
    const my = centerY - radius * sinVal;

    // Terminal ray OM
    ctx.lineWidth = 2.5;
    ctx.strokeStyle = colorAxis;
    ctx.beginPath();
    ctx.moveTo(centerX, centerY);
    ctx.lineTo(mx, my);
    ctx.stroke();

    // Arrow on ray OM
    const dirX = cosVal;
    const dirY = -sinVal;
    const headLen = 8;

    // 7. Angle Arc / Spiral showing turns (Winding Metaphor)
    drawAngleArcOrSpiral(ctx, centerX, centerY, radius, deg, colorAxis);

    // 8. Projections on Ox and Oy (if enabled)
    if (state.showProjections) {
      // Dashed projection lines from M to Ox and Oy
      ctx.strokeStyle = colorMuted;
      ctx.lineWidth = 1.2;
      ctx.setLineDash([4, 3]);

      // M to Ox
      ctx.beginPath();
      ctx.moveTo(mx, my);
      ctx.lineTo(mx, centerY);
      ctx.stroke();

      // M to Oy
      ctx.beginPath();
      ctx.moveTo(mx, my);
      ctx.lineTo(centerX, my);
      ctx.stroke();
      ctx.setLineDash([]);

      // Highlighted COS segment on Ox (from origin O to mx)
      ctx.lineWidth = 4;
      ctx.strokeStyle = colorAxis;
      ctx.beginPath();
      ctx.moveTo(centerX, centerY);
      ctx.lineTo(mx, centerY);
      ctx.stroke();

      // Highlighted SIN segment on Oy (from origin O to my)
      ctx.lineWidth = 4;
      ctx.strokeStyle = colorAxis;
      ctx.beginPath();
      ctx.moveTo(centerX, centerY);
      ctx.lineTo(centerX, my);
      ctx.stroke();

      // Labels on axes
      ctx.fillStyle = colorAxis;
      ctx.font = '600 11px Inter, sans-serif';
      ctx.fillText(`cos = ${cosVal.toFixed(2)}`, mx - 25, centerY + (sinVal >= 0 ? 18 : -10));
      ctx.fillText(`sin = ${sinVal.toFixed(2)}`, centerX + (cosVal >= 0 ? -65 : 12), my + 4);
    }

    // 9. Intersection with Tangent & Cotangent axis (if enabled)
    if (state.showTanCot && Math.abs(cosVal) > 0.05) {
      const tanVal = sinVal / cosVal;
      const tY = centerY - radius * tanVal;
      const xTan = centerX + radius;

      // Draw extended ray through M to tangent line
      if (tY >= 0 && tY <= height) {
        ctx.strokeStyle = colorMuted;
        ctx.setLineDash([2, 2]);
        ctx.beginPath();
        ctx.moveTo(centerX, centerY);
        ctx.lineTo(xTan, tY);
        ctx.stroke();
        ctx.setLineDash([]);

        // Tan intersection point T
        ctx.fillStyle = colorAxis;
        ctx.beginPath();
        ctx.arc(xTan, tY, 4, 0, Math.PI * 2);
        ctx.fill();
        ctx.fillText(`T(1; tan)`, xTan + 8, tY + 4);
      }
    }

    // 10. Draw Point M handle (bold dot with outer ring for tactile feel)
    ctx.fillStyle = colorAxis;
    ctx.beginPath();
    ctx.arc(mx, my, 6, 0, Math.PI * 2);
    ctx.fill();

    ctx.strokeStyle = colorBg;
    ctx.lineWidth = 2;
    ctx.beginPath();
    ctx.arc(mx, my, 8, 0, Math.PI * 2);
    ctx.stroke();

    // Label for M
    ctx.fillStyle = colorAxis;
    ctx.font = '700 13px Inter, sans-serif';
    const offsetX = cosVal >= 0 ? 12 : -28;
    const offsetY = sinVal >= 0 ? -12 : 20;
    ctx.fillText('M', mx + offsetX, my + offsetY);
  }

  // Draw angle arc or multiple-turn Archimedean spiral
  function drawAngleArcOrSpiral(ctx, cx, cy, radius, deg, color) {
    if (Math.abs(deg) < 1) return;

    ctx.save();
    ctx.strokeStyle = color;
    ctx.lineWidth = 1.6;

    const turns = Math.abs(deg) / 360;
    const isPositive = deg > 0;
    const baseArcR = radius * 0.28;

    if (turns <= 1) {
      // Standard single arc with arrow
      const startAngle = 0;
      const endAngle = -deg * (Math.PI / 180); // in canvas, negative is counter-clockwise

      ctx.beginPath();
      ctx.arc(cx, cy, baseArcR, startAngle, endAngle, isPositive);
      ctx.stroke();

      // Small directional arrow at the end of arc
      const endRad = endAngle;
      const ax = cx + baseArcR * Math.cos(endRad);
      const ay = cy + baseArcR * Math.sin(endRad);
      drawTangentArrow(ctx, ax, ay, endRad, isPositive);

    } else {
      // Spiral for multiple turns (Textbook Hình 1.3)
      const steps = Math.min(Math.abs(deg), 720);
      const sign = isPositive ? 1 : -1;
      const rStep = (radius * 0.25) / 720; // gradually grows or shrinks

      ctx.beginPath();
      for (let i = 0; i <= steps; i += 2) {
        const curDeg = i * sign;
        const curRad = -curDeg * (Math.PI / 180);
        const curR = baseArcR + (i * rStep);
        const sx = cx + curR * Math.cos(curRad);
        const sy = cy + curR * Math.sin(curRad);
        if (i === 0) ctx.moveTo(sx, sy);
        else ctx.lineTo(sx, sy);
      }
      ctx.stroke();
    }

    ctx.restore();
  }

  function drawTangentArrow(ctx, x, y, rad, isCounterClockwise) {
    ctx.save();
    ctx.translate(x, y);
    // Tangent angle is perpendicular to radial vector
    const tangentAngle = rad + (isCounterClockwise ? -Math.PI / 2 : Math.PI / 2);
    ctx.rotate(tangentAngle);
    ctx.fillStyle = ctx.strokeStyle;
    ctx.beginPath();
    ctx.moveTo(0, 0);
    ctx.lineTo(-4, -6);
    ctx.lineTo(4, -6);
    ctx.closePath();
    ctx.fill();
    ctx.restore();
  }

  function drawArrow(ctx, x, y, dir, color) {
    ctx.save();
    ctx.fillStyle = color;
    ctx.beginPath();
    if (dir === 'right') {
      ctx.moveTo(x, y);
      ctx.lineTo(x - 8, y - 4);
      ctx.lineTo(x - 8, y + 4);
    } else if (dir === 'up') {
      ctx.moveTo(x, y);
      ctx.lineTo(x - 4, y + 8);
      ctx.lineTo(x + 4, y + 8);
    }
    ctx.closePath();
    ctx.fill();
    ctx.restore();
  }

  // ==========================================================================
  // TAB 2: CLOCK SIMULATION & TURNS VISUALIZER (SGK MỤC 1)
  // ==========================================================================

  let currentClockRot = 60; // 2 o'clock = 60 degrees clockwise from 12

  function initClockSim() {
    const numbersGroup = document.getElementById('clockNumbersGroup');
    const clockHand = document.getElementById('clockHand');
    const clockTrail = document.getElementById('clockArcTrail');
    const btnClockPos = document.getElementById('btnClockPos');
    const btnClockNeg = document.getElementById('btnClockNeg');
    const btnClockReset = document.getElementById('btnClockReset');
    const expText = document.getElementById('clockExpText');

    if (!numbersGroup) return;

    // Render numbers 1 to 12 on clock face
    for (let i = 1; i <= 12; i++) {
      const angle = (i * 30 - 90) * (Math.PI / 180);
      const x = 140 + 95 * Math.cos(angle);
      const y = 140 + 95 * Math.sin(angle);
      const text = document.createElementNS('http://www.w3.org/2000/svg', 'text');
      text.setAttribute('x', x);
      text.setAttribute('y', y);
      text.setAttribute('class', 'clock-num-text');
      text.textContent = i;
      numbersGroup.appendChild(text);
    }

    // Set initial position at 2 o'clock (60 deg)
    if (clockHand) {
      clockHand.style.transform = `rotate(60deg)`;
    }

    if (btnClockPos) {
      btnClockPos.addEventListener('click', () => {
        // Rotate counter-clockwise from 2 to 12 = 60 deg to 0 deg
        if (clockHand) clockHand.style.transform = `rotate(0deg)`;
        if (expText) {
          expText.innerHTML = `<strong>Chiều DƯƠNG (+) (Ngược kim đồng hồ):</strong> Kim từ số 2 quay lùi về số 12, quét một góc là <strong>+\\(\\frac{2}{12}\\) vòng</strong> (\(+60^\\circ = +\\frac{\\pi}{3}\\text{ rad}\)).`;
          renderMath();
        }
        drawClockArc(60, 0, true);
      });
    }

    if (btnClockNeg) {
      btnClockNeg.addEventListener('click', () => {
        // Rotate clockwise from 2 forward to 12 = 60 deg to 360 deg
        if (clockHand) clockHand.style.transform = `rotate(360deg)`;
        if (expText) {
          expText.innerHTML = `<strong>Chiều ÂM (-) (Cùng kim đồng hồ):</strong> Kim từ số 2 quay xuôi đến số 12, quét một góc là <strong>-\\(\\frac{10}{12}\\) vòng</strong> (\(-300^\\circ = -\\frac{5\\pi}{3}\\text{ rad}\)).`;
          renderMath();
        }
        drawClockArc(60, 360, false);
      });
    }

    if (btnClockReset) {
      btnClockReset.addEventListener('click', () => {
        if (clockHand) clockHand.style.transform = `rotate(60deg)`;
        if (clockTrail) clockTrail.setAttribute('d', '');
        if (expText) {
          expText.innerHTML = `Quay kim phút từ vị trí <strong>số 2</strong> về <strong>số 12</strong> theo hai chiều khác nhau để so sánh dấu.`;
        }
      });
    }

    function drawClockArc(startDeg, endDeg, counterClockwise) {
      if (!clockTrail) return;
      const r = 70;
      const cx = 140;
      const cy = 140;

      const a1 = (startDeg - 90) * (Math.PI / 180);
      const a2 = (endDeg - 90) * (Math.PI / 180);

      const x1 = cx + r * Math.cos(a1);
      const y1 = cy + r * Math.sin(a1);
      const x2 = cx + r * Math.cos(a2);
      const y2 = cy + r * Math.sin(a2);

      const largeArc = Math.abs(endDeg - startDeg) > 180 ? 1 : 0;
      const sweepFlag = counterClockwise ? 0 : 1;

      clockTrail.setAttribute('d', `M ${x1} ${y1} A ${r} ${r} 0 ${largeArc} ${sweepFlag} ${x2} ${y2}`);
    }
  }

  // Visualizer for Multiple Turns (Hình 1.3 SGK)
  let currentTurnDeg = 360;

  function initTurnsCanvas() {
    const turnButtons = document.querySelectorAll('.turn-btn');
    turnButtons.forEach(btn => {
      btn.addEventListener('click', () => {
        turnButtons.forEach(b => b.classList.remove('active'));
        btn.classList.add('active');
        const deg = parseFloat(btn.getAttribute('data-turn-deg'));
        currentTurnDeg = deg;
        drawTurnsCanvas(deg);
      });
    });
    drawTurnsCanvas(360);
  }

  function drawTurnsCanvas(targetDeg) {
    const turnsCanvas = document.getElementById('turnsCanvas');
    if (!turnsCanvas) return;
    const ctxT = turnsCanvas.getContext('2d');
    const width = turnsCanvas.width;
    const height = turnsCanvas.height;

    ctxT.clearRect(0, 0, width, height);

    const isDark = state.isDark;
    const colorAxis = isDark ? '#f4f4f5' : '#09090b';
    const colorMuted = isDark ? '#71717a' : '#9ca3af';

    const cx = width / 2;
    const cy = height / 2;

    // Draw initial ray Ou (along positive x)
    ctxT.lineWidth = 2;
    ctxT.strokeStyle = colorAxis;
    ctxT.beginPath();
    ctxT.moveTo(cx, cy);
    ctxT.lineTo(width - 30, cy);
    ctxT.stroke();
    drawArrow(ctxT, width - 30, cy, 'right', colorAxis);

    // Label Ou
    ctxT.fillStyle = colorAxis;
    ctxT.font = '600 12px Inter, sans-serif';
    ctxT.fillText('O', cx - 14, cy + 14);
    ctxT.fillText('u', width - 24, cy - 8);

    // Draw terminal ray Ov
    const rad = targetDeg * (Math.PI / 180);
    const cosVal = Math.cos(rad);
    const sinVal = Math.sin(rad);
    const rayLen = 95;
    const vx = cx + rayLen * cosVal;
    const vy = cy - rayLen * sinVal;

    ctxT.lineWidth = 2.5;
    ctxT.beginPath();
    ctxT.moveTo(cx, cy);
    ctxT.lineTo(vx, vy);
    ctxT.stroke();
    ctxT.fillText('v (tia cuối)', vx + (cosVal >= 0 ? 8 : -65), vy + (sinVal >= 0 ? -6 : 14));

    // Draw spiral rotation path
    const isPositive = targetDeg > 0;
    const totalDeg = Math.abs(targetDeg);
    const maxR = 60;
    const startR = 20;

    ctxT.lineWidth = 1.8;
    ctxT.strokeStyle = colorAxis;
    ctxT.beginPath();

    for (let d = 0; d <= totalDeg; d += 2) {
      const curR = startR + (d / totalDeg) * (maxR - startR);
      const angle = (isPositive ? d : -d) * (Math.PI / 180);
      const px = cx + curR * Math.cos(angle);
      const py = cy - curR * Math.sin(angle);
      if (d === 0) ctxT.moveTo(px, py);
      else ctxT.lineTo(px, py);
    }
    ctxT.stroke();

    // Draw arrow at end of spiral
    const endR = maxR;
    const endAngle = (isPositive ? totalDeg : -totalDeg) * (Math.PI / 180);
    const arrowX = cx + endR * Math.cos(endAngle);
    const arrowY = cy - endR * Math.sin(endAngle);
    drawTangentArrow(ctxT, arrowX, arrowY, -endAngle, isPositive);

    // Caption
    ctxT.fillStyle = colorAxis;
    ctxT.font = '700 13px Inter, sans-serif';
    ctxT.textAlign = 'center';
    ctxT.fillText(`sđ(Ou, Ov) = ${targetDeg > 0 ? '+' : ''}${targetDeg}°`, cx, height - 14);
    ctxT.textAlign = 'left';
  }

  // ==========================================================================
  // TAB 3: ĐƠN VỊ ĐỘ & RADIAN (SGK MỤC 2)
  // ==========================================================================

  function initRadianDefVisual() {
    const slider = document.getElementById('radDefSlider');
    if (!slider) return;

    slider.addEventListener('input', (e) => {
      const rad = parseFloat(e.target.value);
      updateRadianDefSvg(rad);
    });

    updateRadianDefSvg(1.0);
  }

  function updateRadianDefSvg(radVal) {
    const svg = document.getElementById('radDefSvg');
    const valText = document.getElementById('radDefVal');
    const degText = document.getElementById('radDefDeg');
    if (!svg) return;

    const deg = radVal * (180 / Math.PI);
    if (valText) valText.textContent = `${radVal.toFixed(2)} rad`;
    if (degText) degText.textContent = `${deg.toFixed(1)}°`;

    const cx = 160;
    const cy = 130;
    const R = 90;

    const isDark = state.isDark;
    const colorAxis = isDark ? '#f4f4f5' : '#09090b';
    const colorBg = isDark ? '#121215' : '#ffffff';
    const colorMuted = isDark ? '#71717a' : '#a1a1aa';

    const pAx = cx + R;
    const pAy = cy;

    const pBx = cx + R * Math.cos(-radVal);
    const pBy = cy + R * Math.sin(-radVal);

    const isOneRad = Math.abs(radVal - 1.0) < 0.05;

    svg.innerHTML = `
      <!-- Circle outline -->
      <circle cx="${cx}" cy="${cy}" r="${R}" fill="none" stroke="${colorMuted}" stroke-width="1.5" stroke-dasharray="3,3"/>
      
      <!-- Sector fill -->
      <path d="M ${cx} ${cy} L ${pAx} ${pAy} A ${R} ${R} 0 ${radVal > Math.PI ? 1 : 0} 0 ${pBx} ${pBy} Z" 
            fill="${isDark ? 'rgba(255,255,255,0.06)' : 'rgba(0,0,0,0.04)'}"/>

      <!-- Arc AB in bold -->
      <path d="M ${pAx} ${pAy} A ${R} ${R} 0 ${radVal > Math.PI ? 1 : 0} 0 ${pBx} ${pBy}" 
            fill="none" stroke="${colorAxis}" stroke-width="3.5" stroke-linecap="round"/>

      <!-- Radius OA -->
      <line x1="${cx}" y1="${cy}" x2="${pAx}" y2="${pAy}" stroke="${colorAxis}" stroke-width="2"/>
      
      <!-- Radius OB -->
      <line x1="${cx}" y1="${cy}" x2="${pBx}" y2="${pBy}" stroke="${colorAxis}" stroke-width="2"/>

      <!-- Center O -->
      <circle cx="${cx}" cy="${cy}" r="4" fill="${colorAxis}"/>
      <text x="${cx - 16}" y="${cy + 16}" fill="${colorAxis}" font-weight="600" font-size="12">O</text>

      <!-- Point A -->
      <circle cx="${pAx}" cy="${pAy}" r="4" fill="${colorAxis}"/>
      <text x="${pAx + 8}" y="${pAy + 4}" fill="${colorAxis}" font-weight="600" font-size="12">A</text>

      <!-- Point B -->
      <circle cx="${pBx}" cy="${pBy}" r="4" fill="${colorAxis}"/>
      <text x="${pBx + 8}" y="${pBy - 4}" fill="${colorAxis}" font-weight="600" font-size="12">B</text>

      <!-- R Labels -->
      <text x="${cx + R / 2}" y="${cy + 16}" fill="${colorMuted}" font-size="11">R</text>

      <!-- Arc Length Label -->
      <text x="${cx + R * 0.85 * Math.cos(-radVal / 2) + 12}" y="${cy + R * 0.85 * Math.sin(-radVal / 2)}" 
            fill="${colorAxis}" font-weight="700" font-size="12">
        ${isOneRad ? 'Cung AB = R' : `Cung l = ${(radVal).toFixed(2)}R`}
      </text>

      <!-- Center Angle Label -->
      <text x="${cx + 25}" y="${cy - 8}" fill="${colorAxis}" font-weight="600" font-size="11">
        ${isOneRad ? '1 rad' : `${radVal.toFixed(2)} rad`}
      </text>
    `;
  }

  function initConverter() {
    const inputDeg = document.getElementById('inputDeg');
    const inputRad = document.getElementById('inputRad');
    const radFractionResult = document.getElementById('radFractionResult');

    if (inputDeg && inputRad) {
      inputDeg.addEventListener('input', () => {
        const deg = parseFloat(inputDeg.value) || 0;
        const rad = deg * (Math.PI / 180);
        inputRad.value = rad.toFixed(3);
        if (radFractionResult) {
          radFractionResult.innerHTML = `\\(${degToPiFraction(deg)}\\text{ rad}\\)`;
          renderMath();
        }
      });

      inputRad.addEventListener('input', () => {
        const rad = parseFloat(inputRad.value) || 0;
        const deg = rad * (180 / Math.PI);
        inputDeg.value = Math.round(deg);
        if (radFractionResult) {
          radFractionResult.innerHTML = `\\(${degToPiFraction(Math.round(deg))}\\text{ rad}\\)`;
          renderMath();
        }
      });
    }

    // Arc length calculator l = R * alpha
    const arcRadius = document.getElementById('arcRadius');
    const arcAngle = document.getElementById('arcAngle');
    const arcLengthResult = document.getElementById('arcLengthResult');

    function updateArcLength() {
      if (!arcRadius || !arcAngle || !arcLengthResult) return;
      const R = parseFloat(arcRadius.value) || 0;
      const alpha = parseFloat(arcAngle.value) || 0;
      const l = R * alpha;
      arcLengthResult.textContent = `${l.toFixed(2)} cm`;
    }

    if (arcRadius) arcRadius.addEventListener('input', updateArcLength);
    if (arcAngle) arcAngle.addEventListener('input', updateArcLength);
  }

  // ==========================================================================
  // TAB 4: GÓC ĐẶC BIỆT & DẤU 4 GÓC PHẦN TƯ
  // ==========================================================================

  function initSpecialAnglesGrid() {
    // Jump buttons in table
    const tableRows = document.querySelectorAll('#specialAnglesTableBody tr');
    tableRows.forEach(row => {
      const btn = row.querySelector('.btn-table-jump');
      const angle = parseFloat(row.getAttribute('data-angle'));
      if (btn) {
        btn.addEventListener('click', (e) => {
          e.stopPropagation();
          jumpToAngleInCircle(angle);
        });
      }
      row.addEventListener('click', () => {
        jumpToAngleInCircle(angle);
      });
    });

    // Quadrant cards click
    const quadCards = document.querySelectorAll('.quad-card');
    quadCards.forEach(card => {
      card.addEventListener('click', () => {
        const q = parseInt(card.getAttribute('data-q'));
        let angle = 45;
        if (q === 2) angle = 135;
        else if (q === 3) angle = 225;
        else if (q === 4) angle = 315;
        jumpToAngleInCircle(angle);
      });
    });
  }

  function jumpToAngleInCircle(deg) {
    // Switch to circle tab
    const circleTabBtn = document.querySelector('.nav-tab[data-tab="circle-tab"]');
    if (circleTabBtn) circleTabBtn.click();
    setAngle(deg);
    // Smooth scroll to top of interactive section
    const visualizer = document.querySelector('.visualizer-card');
    if (visualizer) {
      visualizer.scrollIntoView({ behavior: 'smooth', block: 'center' });
    }
  }

  // ==========================================================================
  // TAB 5: TRẮC NGHIỆM ĐÁNH GIÁ (MINI QUIZ)
  // ==========================================================================

  const QUIZ_ANSWERS = [
    {
      correct: 1, // B
      exp: '<strong>Giải thích:</strong> Đường tròn lượng giác là đường tròn tâm tại gốc toạ độ \(O(0;0)\), có bán kính \(R = 1\), được định hướng: <em>chiều dương là chiều ngược chiều kim đồng hồ</em> và lấy điểm \(A(1;0)\) làm điểm gốc.'
    },
    {
      correct: 2, // C: 5pi/6
      exp: '<strong>Giải thích:</strong> Áp dụng công thức chuyển đổi: \\(\\alpha = a^\\circ \\cdot \\frac{\\pi}{180} = 150 \\cdot \\frac{\\pi}{180} = \\frac{5\\pi}{6}\\text{ rad}\\).'
    },
    {
      correct: 0, // A: sin > 0, cos < 0
      exp: '<strong>Giải thích:</strong> Theo thần chú <em>"Nhì sin"</em>: Trong góc phần tư thứ II (\\(\\frac{\\pi}{2} < \\alpha < \\pi\\)), chỉ có \\(\\sin\\alpha > 0\\), còn \\(\\cos\\alpha < 0\\), do đó \\(\\tan\\alpha < 0\\) và \\(\\cot\\alpha < 0\\).'
    },
    {
      correct: 1, // B: cos = -1/2, sin = sqrt(3)/2
      exp: '<strong>Giải thích:</strong> Định nghĩa: Hoành độ điểm \(M\) chính là \\(\\cos\\alpha\\) (trục hoành là trục côsin), tung độ điểm \(M\) chính là \\(\\sin\\alpha\\) (trục tung là trục sin). Do đó: \\(\\cos\\alpha = -\\frac{1}{2}\\) và \\(\\sin\\alpha = \\frac{\\sqrt{3}}{2}\\).'
    },
    {
      correct: 2, // C: 405 deg
      exp: '<strong>Giải thích:</strong> Hai góc lượng giác có cùng điểm biểu diễn khi và chỉ khi chúng sai khác nhau một số nguyên lần vòng quay: \\(405^\\circ = 45^\\circ + 1 \\cdot 360^\\circ\\).'
    }
  ];

  function initQuiz() {
    const btnSubmit = document.getElementById('btnSubmitQuiz');
    const btnReset = document.getElementById('btnResetQuiz');
    const scoreBadge = document.getElementById('quizScore');

    if (btnSubmit) {
      btnSubmit.addEventListener('click', () => {
        let score = 0;
        QUIZ_ANSWERS.forEach((item, idx) => {
          const selected = document.querySelector(`input[name="q${idx}"]:checked`);
          const block = document.querySelector(`.question-block[data-qindex="${idx}"]`);
          const expBox = document.getElementById(`exp${idx}`);
          const optionLabels = block.querySelectorAll('.option-label');

          optionLabels.forEach(label => {
            label.classList.remove('is-correct', 'is-wrong');
          });

          if (selected) {
            const userChoice = parseInt(selected.value);
            if (userChoice === item.correct) {
              score++;
              optionLabels[userChoice].classList.add('is-correct');
            } else {
              optionLabels[userChoice].classList.add('is-wrong');
              optionLabels[item.correct].classList.add('is-correct');
            }
          } else {
            // Unanswered: highlight correct answer
            optionLabels[item.correct].classList.add('is-correct');
          }

          if (expBox) {
            expBox.innerHTML = item.exp;
            expBox.classList.add('show');
          }
        });

        if (scoreBadge) {
          scoreBadge.textContent = `Điểm: ${score}/${QUIZ_ANSWERS.length}`;
        }
        renderMath();
      });
    }

    if (btnReset) {
      btnReset.addEventListener('click', () => {
        const radios = document.querySelectorAll('.quiz-container input[type="radio"]');
        radios.forEach(r => (r.checked = false));

        const labels = document.querySelectorAll('.option-label');
        labels.forEach(l => l.classList.remove('is-correct', 'is-wrong'));

        const exps = document.querySelectorAll('.explanation-box');
        exps.forEach(e => {
          e.classList.remove('show');
          e.innerHTML = '';
        });

        if (scoreBadge) scoreBadge.textContent = `Điểm: 0/${QUIZ_ANSWERS.length}`;
      });
    }
  }

  // Run on DOM Content Loaded
  if (document.readyState === 'loading') {
    document.addEventListener('DOMContentLoaded', init);
  } else {
    init();
  }

})();
