"""Simulate a mobile buyer, export a plan, then hand the output to test_pe.py."""
import os, json
from pathlib import Path
from playwright.sync_api import sync_playwright
with sync_playwright() as pw:
    browser=pw.chromium.launch(executable_path=os.getenv('CHROME'))
    for width in [390,1280]:
        p=browser.new_page(viewport={'width':width,'height':844},has_touch=True,is_mobile=width<600)
        p.set_default_timeout(4000)
        errors=[]
        p.on('pageerror',lambda e: errors.append(str(e)))
        p.goto(Path('out/Leonida-Visite.html').resolve().as_uri())
        assert not errors,errors
        assert p.evaluate('document.documentElement.scrollWidth')<=width
        assert p.evaluate('e.ModelCount()')==4774
        p.screenshot(path=f'out/visit-{width}.png')
        def balance():return p.evaluate('e.Balance()')
        def walk(v):p.eval_on_selector('#walk',"(el,v)=>{el.value=v;el.dispatchEvent(new Event('input'))}",v)
        walk(4)
        p.tap('#buy')
        assert '3 m' in p.inner_text('#notice') and balance()==200000
        walk(3)
        p.tap('#buy')
        p.tap('#back')
        assert balance()==200000
        p.tap('#buy');p.tap('#buy')
        assert balance()==155000 and 'Cible' in p.inner_text('#projection')
        p.tap('#turn')
        assert p.evaluate('get(0)[4]')==15
        p.select_option('#objects','0')
        before=p.evaluate('get(0)')
        p.tap('#swap')
        p.fill('#q','chaise')
        p.tap('#list div:first-child button:first-child')
        after=p.evaluate('get(0)')
        assert before[0]!=after[0] and before[1:]==after[1:]
        p.tap('#undo')
        assert p.evaluate('get(0)')==before
        p.tap('#swap')
        p.select_option('#objects','1')
        assert p.locator('#swapNotice').is_hidden()
        p.tap('#market button:nth-child(3)')
        p.tap('#buy')
        assert balance()==155000 and 'insuffisant' in p.inner_text('#notice')
        p.tap('#market button:nth-child(2)')
        p.tap('#buy');p.tap('#buy')
        assert balance()==30000
        p.fill('#q','canapé')
        p.tap('#list div:first-child button:first-child')
        p.tap('#plan',position={'x':90,'y':70})
        p.tap('#turn')
        assert p.evaluate('get(0)[1]')!=500 and p.evaluate('get(0)[4]')==15
        p.tap('#market button:nth-child(1)')
        p.tap('#buy');p.tap('#buy')
        assert balance()==66000
        assert p.evaluate('get(0)[4]')==15
        p.tap('#advanced summary')
        with p.expect_download() as dl:p.tap('#sdk')
        dl.value.save_as('out/config.toml')
        with p.expect_download() as dl:p.tap('#save')
        dl.value.save_as('out/plan.json')
        assert p.evaluate('snapshot()')==json.loads(Path('out/plan.json').read_text())
        with p.expect_download() as dl:p.tap('#session')
        dl.value.save_as('out/mobile.lnd')
        p.on('dialog',lambda dialog:dialog.accept())
        p.reload()
        assert balance()==66000 and p.evaluate('e.HouseState(1)')==2
        assert p.evaluate('snapshot()')==json.loads(Path('out/plan.json').read_text())
        # Damage the most recent copy. The previous transaction is still valid.
        p.evaluate("localStorage.setItem(cacheKey+(serial%2),'corrupt')")
        p.reload()
        assert balance()==30000 and p.evaluate('e.HouseState(1)')==2
        p.tap('#resetVisit')
        assert balance()==200000 and p.evaluate('e.HouseState(1)')==1
        p.set_input_files('#file','out/mobile.lnd')
        p.wait_for_function('e.Balance()===66000')
        assert p.evaluate('e.HouseState(1)')==2
        p.set_input_files('#file','out/test-field.lnd')
        p.wait_for_function("document.getElementById('notice').textContent.includes('PC import')")
        assert balance()==66000 and p.evaluate('e.HouseState(0)')==1
        assert '200 × 90 × 70' in p.inner_text('#bounds')
        assert p.locator('#scene rect[stroke-dasharray]').count()>=3
        old=p.evaluate('snapshot()')
        bad=bytearray(Path('out/mobile.lnd').read_bytes())
        bad[35]^=1
        p.set_input_files('#file',dict(name='corrupt.lnd',mimeType='application/octet-stream',buffer=bytes(bad)))
        p.wait_for_function("document.getElementById('cache').textContent.includes('invalide')")
        assert balance()==66000 and p.evaluate('snapshot()')==old
        p.reload()
        assert p.evaluate('snapshot()')==old and '200 × 90 × 70' in p.inner_text('#bounds')
        assert not errors,errors
        print('PASS Chromium',width,'offer / distance / buy / sell / move / TOML / JSON / session / backup / PC measurements')
        p.close()
    browser.close()
