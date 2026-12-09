"""Package a local source/semantic-map editor. No service, build server or network."""
import base64
import json
from pathlib import Path


def write_review(file, profile, drawing, source):
    template = Path(__file__).with_name('review.html').read_text(encoding='utf-8')
    data = {'profile': profile, 'drawing': drawing,
            'source': 'data:image/jpeg;base64,' + base64.b64encode(source.read_bytes()).decode()}
    # Source images can also be PNG/WebP: use the actual file suffix in the data URI.
    suffix = source.suffix.lower()
    mime = {'.png': 'image/png', '.webp': 'image/webp', '.tif': 'image/tiff', '.tiff': 'image/tiff'}.get(suffix, 'image/jpeg')
    data['source'] = data['source'].replace('image/jpeg', mime, 1)
    if suffix not in ('.jpg', '.jpeg', '.png', '.webp'):
        import cv2
        image = cv2.imread(str(source))
        ok, png = cv2.imencode('.png', image)
        if not ok:
            raise ValueError('Cannot make a browser-readable source preview')
        data['source'] = 'data:image/png;base64,' + base64.b64encode(png).decode()
    payload = json.dumps(data, ensure_ascii=False, separators=(',', ':')).replace('<', '\\u003c')
    Path(file).parent.mkdir(parents=True, exist_ok=True)
    Path(file).write_text(template.replace('/*MAP_READER_DATA*/', payload), encoding='utf-8')
