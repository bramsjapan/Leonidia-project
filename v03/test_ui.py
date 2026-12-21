import os
from playwright.sync_api import sync_playwright
from pathlib import Path
with sync_playwright() as pw:
 b=pw.chromium.launch(executable_path=os.getenv('CHROME'))
 p=b.new_page(viewport={'width':390,'height':844},has_touch=True,is_mobile=True)
 p.on('pageerror',lambda e: print('error',e))
 p.goto(Path('Leonida-Atelier.html').resolve().as_uri())
 print(p.locator('#msg').inner_text(),p.evaluate("document.body.scrollWidth"))
 p.set_default_timeout(5000)
 assert p.evaluate("document.body.scrollWidth")<=390
 assert p.evaluate("all(0).length")==4
 p.tap('#turn')
 assert p.evaluate("get(0)[4]")==15
 p.tap('#copy')
 assert p.evaluate("all(0).length")==5
 p.tap('#undo')
 assert p.evaluate("all(0).length")==4
 p.tap('#redo')
 p.tap('#del')
 p.select_option('#home',index=1)
 p.fill('#q','canapé')
 p.tap('#list div:first-child button:nth-child(2)')
 p.tap('#list div:first-child button:first-child')
 p.tap('#plan',position={'x':90,'y':70})
 assert p.evaluate("get(0)[1]")!=500
 p.locator('#nums input').nth(2).fill("75")
 p.tap('#turn')
 assert p.evaluate('get(0)[3]')==75
 with p.expect_download() as download: p.tap('#save')
 download.value.save_as('exemple.json')
 saved=p.evaluate('snapshot()')
 p.tap('#del')
 p.on('dialog',lambda d:d.accept())
 p.set_input_files('#file','exemple.json')
 p.wait_for_function("document.querySelector('#msg').textContent==='Plan chargé.'")
 assert p.evaluate('snapshot()')==saved
 assert p.evaluate("""()=>{let x=snapshot();x.homes[1][0][1]='INVALID';try{restore(x)}catch{return true}return false}""")
 assert p.evaluate('snapshot()')==saved
 print('PASS mobile Chromium / search / favorite / edit / undo / export / import / rollback')
 b.close()
