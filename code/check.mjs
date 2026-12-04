// Exact checks of Du–Jiang (35), (37) and the integer encoding in the proof.
import assert from "node:assert/strict";

const reverse = a => a.slice().reverse();
const negative = a => a.map(x => -x);
const zeros = n => Array(n).fill(0);

function correlation(a, lag) {
  let sum = 0;
  for (let i = lag; i < a.length; i++) sum += a[i] * a[i - lag];
  return sum;
}

function checkComplementarity(sequences, length) {
  for (const a of sequences) {
    assert.equal(a.length, length);
    assert(a.every(x => x === 1 || x === -1));
  }
  for (let lag = 1; lag < length; lag++) {
    assert.equal(sequences.reduce((sum, a) => sum + correlation(a, lag), 0), 0);
  }
}

function golayTen() {
  const seen = new Map();
  for (let mask = 0; mask < 512; mask++) {
    const a = [1, ...Array.from({length: 9}, (_, i) => mask >> i & 1 ? -1 : 1)];
    const sidelobes = Array.from({length: 9}, (_, i) => correlation(a, i + 1));
    const partner = seen.get(negative(sidelobes).join());
    if (partner) return [partner, a];
    seen.set(sidelobes.join(), a);
  }
  throw new Error("Missing length-10 Golay pair");
}

function sparse([a, b, c, d]) {
  const outside = zeros(a.length);
  const center = zeros(2 * c.length);
  return [
    [...a, ...center, ...b],
    [...outside, ...c, ...d, ...outside],
    [...reverse(b), ...center, ...negative(reverse(a))],
    [...outside, ...reverse(d), ...negative(reverse(c)), ...outside],
  ];
}

function yang(left, right) {
  const [e, f, g, h] = sparse(left);
  const [E, F, G, H] = sparse(right);
  const sum = (...terms) => {
    const a = zeros(e.length * E.length);
    for (const [sign, v, w] of terms) {
      for (let i = 0; i < v.length; i++) {
        for (let j = 0; j < w.length; j++) a[i * w.length + j] += sign * v[i] * w[j];
      }
    }
    return a;
  };
  return [
    sum([1,e,reverse(F)], [-1,reverse(g),E], [1,f,G], [1,h,H]),
    sum([1,reverse(e),E], [1,g,reverse(F)], [-1,f,reverse(H)], [1,h,reverse(G)]),
    sum([1,reverse(f),E], [-1,h,F], [1,e,reverse(H)], [1,g,G]),
    sum([-1,f,F], [-1,reverse(h),E], [1,e,reverse(G)], [-1,g,H]),
  ];
}

const one = [[1], [1], [1], [1]];
const ten = golayTen();
checkComplementarity(ten, 10);
const first = yang(one, [[1, 1], [1, -1], ...ten]);
checkComplementarity(first, 8 * (2 + 10));
const second = yang(first, one);
checkComplementarity(second, 8 * 96 * (1 + 1));
console.log("Full binary quadruples verified at every positive lag for lengths 96 and 1536.");

// This finite test spends the available dyadic budget up to its limit.
// Comparisons, subtractions and the powers-of-two normalization are integral.
const logFloor = n => n.toString(2).length - 1;
const power = e => 1n << BigInt(e);
function nearestGolay(n) {
  let best = 1n;
  for (let t = 1n; t <= n; t *= 10n) {
    const g = t * power(logFloor(n / t));
    if (g > best) best = g;
  }
  return best;
}
let nonDyadic = 0;
function summand(x) {
  const L = logFloor(x);
  let used = 0, length = 1n, u = power(L);
  function include(h, g) {
    const A = power(h);
    if (used + h + 3 > L || (x - u) * A < u * g) return false;
    const before = u;
    length *= 8n * (A + g);
    used += h + 3;
    u = length * power(L - used);
    assert.equal(u * A, before * (A + g));
    assert(u <= x);
    if ((g & (g - 1n)) !== 0n) nonDyadic++;
    return true;
  }
  for (let h = 1; h <= 4; h++) include(h, 1n);
  while (u < x) {
    const deltaNumerator = x - u;
    const j = logFloor(u / deltaNumerator);
    if (j < 1 || used + 2*j + 3 > L) break;
    const v = power(2*j) * deltaNumerator / u;
    const g = nearestGolay(v);
    assert(include(2*j, g));
  }
  return u;
}
function checkSum(x) {
  let remainder = x, sum = 0n;
  while (remainder > 0n) {
    const u = summand(remainder);
    assert(u > 0n && u <= remainder);
    sum += u;
    remainder -= u;
  }
  assert.equal(sum, x);
}
for (let x = 1n; x <= 4096n; x++) checkSum(x);
for (const L of [64, 128, 256, 512, 1024, 2048]) {
  for (const d of [1n, 7n, 31n, 101n]) {
    checkSum(power(L) * 173n / (106n + d % 19n) + d);
    checkSum(power(L) - d);
  }
}
assert(nonDyadic > 0);
console.log("Exact sums verified for 4096 consecutive and 48 larger inputs, including factors divisible by 5.");
