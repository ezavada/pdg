// Export atlas cells as reusable PNG files. No creative image transformations.
// Requires sharp: NODE_PATH=/path/to/node_modules node package-atlas.cjs
const sharp = require('sharp');
const path = require('node:path');
const fs = require('node:fs/promises');

(async () => {
  const root = __dirname;
  await fs.mkdir(path.join(root, 'poses'), { recursive: true });
  const layouts = {};
  // Image generation leaves unequal gutters between rows. These reviewed
  // boundaries lie inside the blank gutters, preventing adjacent-row bleed.
  const rowBands = {
    front: [[20, 322], [322, 624], [624, 980]],
    '45deg': [[20, 320], [320, 618], [618, 980]],
    side: [[0, 318], [318, 633], [633, 994]],
  };
  for (const angle of ['front', '45deg', 'side']) {
    const source = path.join(root, `mouth-atlas-${angle}.png`);
    const { width, height } = await sharp(source).metadata();
    if (width !== 1536 || height !== 1024) throw new Error('Review row boundaries for a changed atlas size.');
    layouts[angle] = { image: `mouth-atlas-${angle}.png`, width, height, poses: {} };
    for (let i = 0; i < 12; i++) {
      const col = i % 4, row = Math.floor(i / 4);
      const left = Math.round(col * width / 4);
      const top = rowBands[angle][row][0];
      const right = Math.round((col + 1) * width / 4);
      const bottom = rowBands[angle][row][1];
      const pid = `P${String(i + 1).padStart(2, '0')}`;
      layouts[angle].poses[pid] = { x:left, y:top, width:right-left, height:bottom-top };
      await sharp(source).extract({ left, top, width: right - left, height: bottom - top })
        .png().toFile(path.join(root, 'poses', `${pid}-${angle}.png`));
    }
  }
  await fs.writeFile(path.join(root, 'atlas-layout.json'), JSON.stringify(layouts, null, 2)+'\n');
  console.log('Exported 36 pose images from the original atlas cells.');
})().catch(error => { console.error(error); process.exitCode = 1; });
