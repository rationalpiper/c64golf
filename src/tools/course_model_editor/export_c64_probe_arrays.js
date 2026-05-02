"use strict";

const fs = require("fs");
const path = require("path");
const vm = require("vm");

const repoRoot = path.resolve(__dirname, "../../..");
const editorPath = path.join(__dirname, "index.html");
const cPath = path.join(repoRoot, "src/c64/game/generated_hole_standard_hires_probe.c");

function fakeElement(id) {
  return {
    id,
    width: id === "perspective" ? 320 : id === "topdown" ? 640 : 260,
    height: id === "perspective" ? 200 : id === "topdown" ? 480 : 86,
    value: "",
    textContent: "",
    innerHTML: "",
    className: "",
    addEventListener() {},
    appendChild() {},
    remove() {},
    click() {},
    select() {},
    querySelectorAll() { return []; },
    classList: { toggle() {} },
    getContext() {
      return {
        clearRect() {}, fillRect() {}, beginPath() {}, moveTo() {}, lineTo() {},
        closePath() {}, clip() {}, fill() {}, stroke() {}, arc() {}, save() {},
        restore() {}, fillText() {}, createPattern() { return null; }
      };
    }
  };
}

function loadEditorExports() {
  const html = fs.readFileSync(editorPath, "utf8");
  const scriptMatch = html.match(/<script>\s*([\s\S]*?)\s*<\/script>/);
  if (!scriptMatch) throw new Error("Could not find editor script block");

  const elements = new Map();
  const document = {
    getElementById(id) {
      if (!elements.has(id)) elements.set(id, fakeElement(id));
      return elements.get(id);
    },
    createElement(tag) {
      return fakeElement(tag);
    },
    addEventListener() {},
    body: { appendChild() {} },
    execCommand() { return true; }
  };

  let script = scriptMatch[1].replace(/\n\s*init\(\);\s*$/, "");
  script += "\n globalThis.__courseModel = { holes, generate, cameras, pointAt, projectPoint, initializeElevationOffsets, state, TERRAIN };";
  const context = vm.createContext({
    console,
    document,
    Blob: function Blob() {},
    URL: { createObjectURL() { return ""; }, revokeObjectURL() {} },
    navigator: {},
    window: {},
    Math,
    Date,
    JSON,
    Number,
    String,
    Array,
    Object,
    Set,
    Map
  });
  vm.runInContext(script, context, { filename: editorPath });
  return context.__courseModel;
}

function sampleFour(points) {
  if (points.length === 4) return points;
  if (points.length < 4) {
    const out = points.slice();
    while (out.length < 4) out.push(points[points.length - 1]);
    return out;
  }
  return [
    points[0],
    points[Math.floor(points.length * 0.25)],
    points[Math.floor(points.length * 0.5)],
    points[Math.floor(points.length * 0.75)]
  ];
}

function projectedQuad(model, poly, camera, projectPoint) {
  const pts = sampleFour(poly.points).map(p => {
    const q = projectPoint(p, model, camera);
    return {
      x: Math.max(0, Math.min(319, Math.round(q.x))),
      y: Math.max(0, Math.min(199, Math.round(q.y)))
    };
  });
  let minY = Math.min(...pts.map(p => p.y));
  let maxY = Math.max(...pts.map(p => p.y));
  if (minY === maxY) {
    pts[2].y = Math.min(199, pts[2].y + 1);
    pts[3].y = Math.min(199, pts[3].y + 1);
    if (pts[2].y === minY && minY > 0) {
      pts[0].y -= 1;
      pts[1].y -= 1;
    }
  }
  return pts;
}

function wrapArray(name, values, columns) {
  const lines = [`static const unsigned char ${name}[${values.length}] = {`];
  for (let i = 0; i < values.length; i += columns) {
    lines.push("    " + values.slice(i, i + columns).join(", ") + ",");
  }
  lines.push("};");
  return lines.join("\n");
}

function buildArrayBlock() {
  const editor = loadEditorExports();
  editor.initializeElevationOffsets();
  editor.state.budget = 600;
  editor.state.cameraIndex = 1;
  const result = editor.generate(editor.holes[0], 600);
  const camera = editor.cameras[1];
  const terrainIds = {
    base: 0, rough: 1, fairway: 2, green: 3, water: 4, bunker: 5,
    water_shadow: 6, water_highlight: 7, bunker_lip: 8, bunker_shadow: 9,
    fairway_shadow: 10, fairway_highlight: 11, green_shadow: 12, green_highlight: 13
  };

  const terrains = [];
  const xlo = [];
  const xhi = [];
  const y = [];
  for (const poly of result.polygons) {
    const quad = projectedQuad(result.model, poly, camera, editor.projectPoint);
    terrains.push(terrainIds[poly.type]);
    let bits = 0;
    for (let i = 0; i < 4; i++) {
      if (quad[i].x >= 256) bits |= (1 << i);
      xlo.push(quad[i].x & 255);
      y.push(quad[i].y);
    }
    xhi.push(bits);
  }

  return [
    `#define POLY_COUNT ${terrains.length}`,
    "",
    wrapArray("poly_terrain", terrains, 30),
    "",
    wrapArray("poly_xlo", xlo, 24),
    "",
    wrapArray("poly_xhi", xhi, 30),
    "",
    wrapArray("poly_y", y, 24),
    "",
    `/* Export summary: ${terrains.length} quad records, source hole ${result.model.name}, lateral curvature pass. */`
  ].join("\n");
}

function main() {
  const source = fs.readFileSync(cPath, "utf8");
  const block = buildArrayBlock();
  const generatedBlockPattern = /#define POLY_COUNT \d+[\s\S]*?\/\* Export summary:.*?\*\//;
  if (!generatedBlockPattern.test(source)) throw new Error("Could not find generated array block");
  const next = source.replace(generatedBlockPattern, block);
  fs.writeFileSync(cPath, next);
  console.log(`Updated ${path.relative(repoRoot, cPath)}`);
}

main();
