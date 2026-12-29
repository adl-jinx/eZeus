#!/usr/bin/env python3
"""Export named goods from the user's installed packs, with a searchable gallery.

Requires Pillow. Does not alter game packs. Mirrors follow eSpriteLoader's
loadSkipFlipped mapping. Original art is exported only to the local browse folder.
"""
import argparse
import html
import io
import json
import math
from pathlib import Path
import re
import shutil
from PIL import Image, ImageOps

repo = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--output', type=Path, default=repo.parent/'eZeus-extracted-assets')
parser.add_argument('--game-data', type=Path, default=Path.home()/'Games/eZeus Dev/eZeus')
args = parser.parse_args()
out = args.output.resolve()
out.mkdir(parents=True, exist_ok=True)

pack_names = {'i':'interface.e','i15':'i15.e','i30':'i30.e','i45':'i45.e','i60':'i60.e'}
entries = {name:(pack,int(offset),int(length)) for name,pack,offset,length in re.findall(
    r'\{"([^"]+)", eBinaryData\{eFileId::(\w+), (\d+), (\d+)\}\}',(repo/'esplitbinary.h').read_text())}
atlases, metadata = {}, {}
records = []

def frame(atlas, zoom, index, mirror=False):
    key = (atlas,zoom)
    if key not in metadata:
        text = (repo/f'spriteData/{atlas}{zoom}.h').read_text()
        metadata[key] = {int(i):tuple(map(int,(t,x,y,w,h))) for t,x,y,w,h,i in re.findall(
            r'eSpriteData\{\s*(-?\d+)\s*,\s*(\d+)\s*,\s*(\d+)\s*,\s*(\d+)\s*,\s*(\d+)\s*\},\s*//\s*(\d+)',text)}
    tid,x,y,w,h = metadata[key][index]
    assert tid>=0 and w>0 and h>0, (atlas,zoom,index)
    name = f'{zoom}/{atlas}_{tid}.png'
    if name not in atlases:
        pack,offset,length = entries[name]
        with (args.game_data/pack_names[pack]).open('rb') as f:
            f.seek(offset); data=f.read(length)
        assert len(data)==length
        with Image.open(io.BytesIO(data)) as im:
            atlases[name]=im.convert('RGBA')
    image=atlases[name].crop((x,y,x+w,y+h))
    return ImageOps.mirror(image) if mirror else image

def save(resource, zoom, name, image, source):
    path=out/f'resources/{zoom}/{resource}/{name}.png'
    path.parent.mkdir(parents=True,exist_ok=True)
    image.save(path)
    records.append({'resource':resource,'zoom':zoom,'file':str(path.relative_to(out)),
                    'size':list(image.size),'source':source})

# First original frame IDs as used by the texture loaders, not extraction row IDs.
# resource: label, storage atlas/start/quantity, UI atlas/frame, cart atlas/start/loads
specs={
 'urchin':('Urchin','stor_bays',1,4,'interface_stor_bays',117,'cart',8436,3),
 'fish':('Fish','stor_bays',5,4,'interface_stor_bays',118,'cart',8460,3),
 'meat':('Meat','stor_bays',9,4,'interface_stor_bays',119,'cart',8484,3),
 'cheese':('Cheese','stor_bays',13,4,'interface_stor_bays',120,'cart',8508,3),
 'carrots':('Carrots','stor_bays',17,4,'interface_stor_bays',121,'cart',8532,3),
 'onions':('Onions','stor_bays',21,4,'interface_stor_bays',122,'cart',8556,3),
 'wheat':('Wheat','stor_bays',25,4,'interface_stor_bays',123,'cart',8580,3),
 'wood':('Wood','stor_bays',29,4,'interface_stor_bays',124,None,0,0),
 'bronze':('Bronze','stor_bays',33,4,'interface_stor_bays',125,'cart',8604,2),
 'marble':('Marble','stor_bays',37,4,'interface_stor_bays',126,None,0,0),
 'grapes':('Grapes','stor_bays',41,4,'interface_stor_bays',127,'cart',8620,3),
 'olives':('Olives','stor_bays',45,4,'interface_stor_bays',128,'cart',8644,3),
 'wool':('Wool / fleece','stor_bays',49,4,'interface_stor_bays',129,'cart',8668,2),
 'armor':('Armor','stor_bays',53,4,'interface_stor_bays',131,'cart',8684,2),
 'sculpture':('Sculpture','stor_bays',57,1,'interface_stor_bays',132,None,0,0),
 'olive-oil':('Olive oil','stor_bays',58,4,'interface_stor_bays',133,'cart',8700,2),
 'wine':('Wine','stor_bays',62,4,'interface_stor_bays',134,'cart',8716,2),
 'oranges':('Oranges','storage',87,4,'poseidonUnits',114,'orangesCart',1091,3),
 'black-marble':('Black marble','storage',91,4,'poseidonUnits',116,None,0,0),
 'orichalc':('Orichalc','storage',95,4,'poseidonUnits',115,'orichalcCart',1115,2),
 'horse':('Horse',None,0,0,'interface_stor_bays',130,None,0,0),
 'chariot':('Chariot',None,0,0,'poseidonUnits',117,None,0,0),
}
for resource,spec in specs.items():
    label,storage,start,quantities,ui,icon,cart,cart_start,loads=spec
    for zoom in (15,30):
        save(resource,zoom,'icon',frame(ui,zoom,icon),f'{ui}: original frame {icon}')
        if storage:
            for i in range(quantities):
                save(resource,zoom,f'storage-{i+1}',frame(storage,zoom,start+i),f'{storage}: original frame {start+i}')
        if cart:
            for quantity in range(loads):
                for direction in range(8):
                    mirror=4<=direction<=6
                    native=6-direction if mirror else direction
                    original=cart_start+8*quantity+native
                    save(resource,zoom,f'cart-direction-{direction+1}-load-{quantity+1}',
                         frame(cart,zoom,original,mirror),f'{cart}: original frame {original}'+(' mirrored' if mirror else ''))

# Salt uses the game's current generated art, not a row in the original packs.
warehouse_positions=[[(18,10)],[(9,7),(27,16)],[(18,2),(7,13),(29,13)],[(18,1),(7,8),(29,8),(18,16)]]
for zoom in (15,30,45,60):
    for kind in ('sack','building-sack','icon'):
        with Image.open(repo/f'assets/resources/salt/{kind}/{zoom}.png') as im:
            save('salt',zoom,kind,im.convert('RGBA'),f'custom salt {kind}: {zoom}.png')
    if zoom not in (15,30): continue
    scale=zoom/30
    sack=Image.open(repo/f'assets/resources/salt/sack/{zoom}.png').convert('RGBA')
    for quantity,positions in enumerate(warehouse_positions,1):
        image=Image.new('RGBA',(int(58*scale),int(50*scale)))
        image.alpha_composite(frame('stor_bays',zoom,115),(0,int(14*scale)))
        resized=sack.resize((int(22*scale),int(22*scale)),Image.Resampling.NEAREST)
        for x,y in positions:
            image.alpha_composite(resized,(math.floor(x*scale+.5),math.floor(y*scale+.5)))
        save('salt',zoom,f'storage-{quantity}',image,'custom salt + original empty warehouse bay 115; same runtime layout')
    beds=[(12,12),(13,9),(17,10),(13,12),(19,10),(25,9),(24,12),(13,12)]
    for direction,(x,y) in enumerate(beds):
        mirror=4<=direction<=6
        native=6-direction if mirror else direction
        base=frame('cart',zoom,8428+native,mirror)
        for load in (1,2):
            image=Image.new('RGBA',(base.width,base.height+int(8*scale)))
            image.alpha_composite(base,(0,int(8*scale)))
            cargo=sack.resize((int(10*scale),int(10*scale)),Image.Resampling.NEAREST)
            image.alpha_composite(cargo,(math.floor((x-5)*scale+.5),math.floor(y*scale+.5)))
            if load==2: image.alpha_composite(cargo,(math.floor((x+1)*scale+.5),math.floor((y+3)*scale+.5)))
            save('salt',zoom,f'cart-direction-{direction+1}-load-{load}',image,'custom salt + original empty cart; same runtime layout')

style='''<style>body{background:#242a30;color:#eee;font:16px system-ui;margin:28px}a{color:#9ed2ff}input{font:inherit;padding:12px;width:min(600px,90%)}.grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(210px,1fr));gap:16px;margin-top:24px}.card{background:#384149;padding:14px;border-radius:10px;overflow-wrap:anywhere}.card img{width:100%;height:180px;object-fit:contain;image-rendering:pixelated;background:#788363}.card a{display:block;margin-top:8px}p{line-height:1.6}</style>'''
def page(title,body):
    return '<!doctype html><meta charset="utf-8"><title>'+html.escape(title)+'</title>'+style+'<h1>'+html.escape(title)+'</h1>'+body
labels={key:value[0] for key,value in specs.items()};labels['salt']='Salt (custom)'
previewdir=out/'previews/resources';previewdir.mkdir(parents=True,exist_ok=True)
cards=[]
for resource,label in labels.items():
    items=[r for r in records if r['resource']==resource]
    preview=next((r for r in reversed(items) if r['zoom']==30 and '/storage-' in r['file']),None)
    if preview is None: preview=next(r for r in items if r['zoom']==30 and r['file'].endswith('/icon.png'))
    shutil.copy2(out/preview['file'],previewdir/(resource+'.png'))
    body='<a href="../resources.html">All resources</a><p>PNG files at native game sizes. Storage images include their floor and preserve the original bottom anchor. Cart directions include mirrored views. The icon is a separate image.</p>'
    for zoom in sorted({r['zoom'] for r in items}):
        body+=f'<h2>Tile height {zoom}</h2><div class="grid">'
        for r in (r for r in items if r['zoom']==zoom):
            name=Path(r['file']).stem
            body+=f'<div class="card"><a href="../{r["file"]}"><img loading="lazy" src="../{r["file"]}">{name}</a><p>{r["size"][0]} × {r["size"][1]}</p></div>'
        body+='</div>'
    (out/f'resources/{resource}.html').write_text(page(label,body))
    cards.append(f'<div class="card" data-name="{html.escape((resource+" "+label+" resource").lower())}"><a href="resources/{resource}.html"><img loading="lazy" src="previews/resources/{resource}.png">{html.escape(label)} — resource</a></div>')
filterbox='''<input placeholder="Find wine, wool, salt, fish…" oninput="document.querySelectorAll('.card').forEach(c=>c.hidden=!c.dataset.name.includes(this.value.toLowerCase()))">'''
(out/'resources.html').write_text(page('Resource sprites','<a href="index.html">All game assets</a><p>Named goods, separate from their production buildings: inventory quantities, UI icons, and cart cargo. Original game art is copied from your installed packs; salt uses the current custom art.</p>'+filterbox+'<div class="grid">'+''.join(cards)+'</div>'))
index=out/'index.html'
if index.exists():
    text=index.read_text()
    text=re.sub(r'<!-- NAMED_RESOURCES_START -->.*?<!-- NAMED_RESOURCES_END -->','',text,flags=re.S)
    text=re.sub(r'<p id="resource-nav">.*?</p>','',text,flags=re.S)
    text=text.replace('<h1>eZeus asset browser</h1>','<h1>eZeus asset browser</h1><p id="resource-nav"><a href="resources.html"><strong>Browse named resources: wine, salt, wool, and other goods</strong></a></p>')
    block='<!-- NAMED_RESOURCES_START -->'+''.join(cards)+'<!-- NAMED_RESOURCES_END -->'
    text=text.replace('<div class="grid">','<div class="grid">'+block,1)
    index.write_text(text)
(out/'resource-manifest.json').write_text(json.dumps(records,indent=2))
(out/'resources/README.txt').write_text('''Open ../resources.html to browse named resource sprites.
The 15/ and 30/ folders contain goods by resource name. Wine is in 30/wine/;
its storage-1.png through storage-4.png are the original warehouse quantities.
Each icon.png is the separate UI icon. Cart files include directions and loads.
Original row/frame IDs and asset sources are recorded in ../resource-manifest.json.
Salt is the current custom resource, exported at all prepared sizes for icon/sack,
and the installed game sizes 15/30 for storage and cart compositions.
These are local editable copies; modifying them does not automatically repack or
change the game. Production building images remain in the main asset browser.
''')
print(f'Exported {len(records)} named resource images across {len(labels)} resources to {out}/resources.html')
