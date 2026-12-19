// CORE START — pure arithmetic and state logic (no DOM). Used by the page and by the Node verification tests.
const CZ_CEIL = 1000000n;
function czGcd(a, b) { a = a < 0n ? -a : a; b = b < 0n ? -b : b; while (b) { const t = a % b; a = b; b = t; } return a || 1n; }
function czRat(n, d) { if (d < 0n) { n = -n; d = -d; } if (n === 0n) return { n: 0n, d: 1n }; const g = czGcd(n, d); return { n: n / g, d: d / g }; }
function czRatNeg(a) { if (a.huge) return { huge: true, sign: -a.sign }; if (a.error) return a; return { n: -a.n, d: a.d }; }
function czRatAdd(a, b) {
  if (a.error || b.error) return { error: true };
  if (a.huge && b.huge) return a.sign === b.sign ? a : { error: true };
  if (a.huge) return a; if (b.huge) return b;
  return czRat(a.n * b.d + b.n * a.d, a.d * b.d);
}
function czRatSub(a, b) { return czRatAdd(a, czRatNeg(b)); }
function czRatMul(a, b) {
  if (a.error || b.error) return { error: true };
  if (a.huge || b.huge) {
    const other = a.huge ? b : a;
    if (!other.huge && other.n === 0n) return czRat(0n, 1n);
    const sa = a.huge ? a.sign : (a.n < 0n ? -1 : 1);
    const sb = b.huge ? b.sign : (b.n < 0n ? -1 : 1);
    return { huge: true, sign: sa * sb };
  }
  return czRat(a.n * b.n, a.d * b.d);
}
function czRatDiv(a, b) {
  if (a.error || b.error) return { error: true };
  if (!b.huge && b.n === 0n) return { error: true };
  if (b.huge) return czRat(0n, 1n);
  if (a.huge) { const sb = b.n < 0n ? -1 : 1; return { huge: true, sign: a.sign * sb }; }
  return czRat(a.n * b.d, a.d * b.n);
}
function czFloorDiv(n, d) { let q = n / d; const r = n % d; if (r !== 0n && ((r < 0n) !== (d < 0n))) q -= 1n; return q; }
function czRatMod(a, b) {
  if (a.error || b.error || a.huge || b.huge) return { error: true };
  if (b.n === 0n) return { error: true };
  let num = a.n * b.d, den = a.d * b.n;
  if (den < 0n) { num = -num; den = -den; }
  const q = czFloorDiv(num, den);
  return czRatSub(a, czRatMul(czRat(q, 1n), b));
}
function czDigitLen(x) { return (x < 0n ? -x : x).toString().length; }
function czPowRat(base, exp) {
  if (base.error) return base;
  if (exp < 0n) return { error: true };
  if (exp === 0n) return czRat(1n, 1n);
  if (base.huge) return (base.sign > 0 || exp % 2n === 0n) ? { huge: true, sign: 1 } : base;
  if (base.n === 0n) return czRat(0n, 1n);
  const absN = base.n < 0n ? -base.n : base.n;
  const absGt1 = absN > base.d, absLt1 = absN < base.d;
  const finalSign = (base.n < 0n && exp % 2n === 1n) ? -1 : 1;
  if (exp > 100000n) {
    if (absGt1) return { huge: true, sign: finalSign };
    if (absLt1) return czRat(0n, 1n);
    return czRat(BigInt(finalSign), 1n);
  }
  function mulCap(x, y) {
    const r = czRatMul(x, y);
    if (r.huge || r.error) return r;
    if (czDigitLen(r.n) > 2000 || czDigitLen(r.d) > 2000) {
      if (absGt1) return { huge: true, sign: finalSign };
      if (absLt1) return czRat(0n, 1n);
    }
    return r;
  }
  let result = czRat(1n, 1n), b = base, e = exp;
  while (e > 0n) {
    if (e & 1n) { result = mulCap(result, b); if (result.huge || result.error) return result; }
    e >>= 1n;
    if (e > 0n) { b = mulCap(b, b); if (b.huge) return absGt1 ? { huge: true, sign: finalSign } : b; if (b.error) return b; }
  }
  return result;
}
function czApply(op, a, b) {
  switch (op) {
    case 'add': return czRatAdd(a, b);
    case 'sub': return czRatSub(a, b);
    case 'mul': return czRatMul(a, b);
    case 'div': return czRatDiv(a, b);
    case 'mod': return czRatMod(a, b);
    case 'pow': {
      if (b.error) return { error: true };
      if (b.huge) {
        if (a.huge) return a;
        if (!a.error && a.n === 0n) return czRat(0n, 1n);
        if (!a.error && a.n === a.d) return czRat(1n, 1n);
        if (!a.error && (a.n < 0n ? -a.n : a.n) > a.d) return { huge: true, sign: 1 };
        if (!a.error && (a.n < 0n ? -a.n : a.n) < a.d) return czRat(0n, 1n);
        return { error: true };
      }
      if (b.d !== 1n || b.n < 0n) return { error: true };
      return czPowRat(a, b.n);
    }
  }
  return { error: true };
}
function czPrec(op) { return op === 'pow' ? 3 : (op === 'mul' || op === 'div' || op === 'mod') ? 2 : 1; }
function czEvaluate(values, ops) {
  if (!values.length) return { error: true };
  let vi = 0;
  function parseAtom() { return values[vi++]; }
  function parseExpr(minPrec) {
    let left = parseAtom();
    while (vi - 1 < ops.length) {
      const op = ops[vi - 1], prec = czPrec(op);
      if (prec < minPrec) break;
      const right = parseExpr(op === 'pow' ? prec : prec + 1);
      left = czApply(op, left, right);
    }
    return left;
  }
  return parseExpr(1);
}
function czEffective(operand, value) {
  let r = czRat(value, 1n);
  for (const u of operand.unary) {
    if (r.huge || r.error) break;
    if (u === 'sq') r = czRatMul(r, r);
    else if (u === 'pct') r = czRat(r.n, r.d * 100n);
  }
  return r;
}
const CZ_OPSYM = { add: '+', sub: '−', mul: '×', div: '÷', mod: 'mod', pow: '^' };
function czFormatInt(v) { if (v < 1n) return '0'; if (v > CZ_CEIL) return '∞'; return v.toString(); }
function czOperandText(value, unary) { let t = czFormatInt(value); for (const u of unary) t += (u === 'sq' ? '²' : '%'); return t; }
function czExpressionText(operands, ops, values) {
  if (!operands.length) return '';
  const parts = operands.map((o, i) => czOperandText(values[i], o.unary));
  let out = parts[0];
  for (let i = 0; i < ops.length; i++) {
    const sym = CZ_OPSYM[ops[i]];
    out += (ops[i] === 'pow' ? sym : ' ' + sym + ' ') + (parts[i + 1] !== undefined ? parts[i + 1] : '?');
  }
  return out;
}
function czFormatResultEx(r) {
  if (!r || r.error) return { text: 'Error', html: 'Error' };
  if (r.huge) { const s = r.sign > 0 ? '∞' : '0'; return { text: s, html: s }; }
  if (r.n < r.d) return { text: '0', html: '0' };
  if (r.n > CZ_CEIL * r.d) return { text: '∞', html: '∞' };
  const ip = r.n / r.d;
  let rem = r.n % r.d;
  if (rem === 0n) { const s = ip.toString(); return { text: s, html: s }; }
  const digits = [], seen = new Map();
  let cycleStart = -1, terminated = false;
  for (let i = 0; i < 12; i++) {
    if (rem === 0n) { terminated = true; break; }
    if (seen.has(rem)) { cycleStart = seen.get(rem); break; }
    seen.set(rem, i);
    rem *= 10n;
    digits.push((rem / r.d).toString());
    rem %= r.d;
  }
  if (!terminated && cycleStart < 0) {
    if (rem === 0n) terminated = true;
    else if (seen.has(rem)) cycleStart = seen.get(rem);
  }
  if (terminated) { const s = ip.toString() + '.' + digits.join(''); return { text: s, html: s }; }
  if (cycleStart >= 0) {
    const prefix = digits.slice(0, cycleStart).join('');
    const cyc = digits.slice(cycleStart).join('');
    const text = ip.toString() + '.' + prefix + cyc.split('').map((c) => c + '̅').join('');
    const html = ip.toString() + '.' + prefix + '<span class="cz-over">' + cyc + '</span>';
    return { text, html };
  }
  const f = r.n.toString() + '/' + r.d.toString();
  return { text: f, html: f };
}
function czFormatResult(r) { return czFormatResultEx(r).text; }
function czCollatz(v) { if (v === 0n) return 0n; return v % 2n === 0n ? v / 2n : 3n * v + 1n; }
function czCreateState(operands, ops) {
  const orig = operands.map((o) => o.orig);
  return { operands, ops, curr: [...orig], click: 0, history: [[...orig]] };
}
function czStateComplete(s) { return s.operands.length >= 1 && s.ops.length === s.operands.length - 1; }
function czStateNext(s) {
  if (s.click + 1 < s.history.length) { s.click++; s.curr = [...s.history[s.click]]; }
  else { s.curr = s.curr.map(czCollatz); s.click++; s.history.push([...s.curr]); }
  return s;
}
function czStateBack(s) { if (s.click > 0) { s.click--; s.curr = [...s.history[s.click]]; } return s; }
function czStateClick0(s) { s.click = 0; s.curr = s.operands.map((o) => o.orig); s.history = [[...s.curr]]; return s; }
function czStateResult(s) {
  if (!czStateComplete(s)) return null;
  const vals = s.operands.map((o, i) => czEffective(o, s.curr[i]));
  return czEvaluate(vals, s.ops);
}
function czStateText(s, original) {
  const vals = original ? s.operands.map((o) => o.orig) : s.curr;
  return czExpressionText(s.operands, s.ops, vals);
}
function czLine(s) {
  const r = czStateResult(s);
  return czStateText(s, false) + ' = ' + (r ? czFormatResult(r) : '');
}
if (typeof module !== 'undefined' && module.exports) {
  module.exports = { CZ_CEIL, czRat, czRatAdd, czRatSub, czRatMul, czRatDiv, czRatMod, czPowRat, czApply, czEvaluate, czEffective, czFormatInt, czFormatResult, czFormatResultEx, czCollatz, czCreateState, czStateComplete, czStateNext, czStateBack, czStateClick0, czStateResult, czStateText, czLine };
}
// CORE END