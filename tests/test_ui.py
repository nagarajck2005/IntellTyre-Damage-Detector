from pathlib import Path
from playwright.sync_api import sync_playwright
import csv
root=Path(__file__).resolve().parents[1]
with sync_playwright() as p:
 browser=p.chromium.launch(executable_path='/usr/bin/chromium',headless=True,args=['--no-sandbox'])
 page=browser.new_page(viewport={'width':900,'height':1000});errors=[];page.on('pageerror',lambda e:errors.append(str(e)))
 page.set_content((root/'demo/index.html').read_text());n=0
 for case in csv.DictReader((root/'tests/cases.csv').open()):
  page.locator('#pa').fill(case['pa']);page.locator('#ready').set_checked(case['ready']=='1');page.locator('#metal').set_checked(case['metal']=='1')
  assert page.locator('#message').inner_text()==case['message'],case
  assert page.locator('#buzzer').inner_text()==('ON' if case['alarm']=='1' else 'OFF'),case
  n+=1
 page.locator('#pa').fill('');assert page.locator('#message').inner_text()=='ERROR + METAL'
 page.locator('#reset').click();assert page.locator('#message').inner_text()=='NORMAL (DEMO)' and page.locator('#pa').input_value()=='101325'
 page.locator('#slider').fill('80000');assert page.locator('#pa').input_value()=='80000';assert page.locator('#message').inner_text()=='LOW PRESSURE'
 page.locator('#reset').click();pass
 page.set_viewport_size({'width':375,'height':812});assert page.evaluate('document.documentElement.scrollWidth <= innerWidth');pass
 assert not errors,errors
 print(f'Chromium: {n} shared cases + empty input, reset, slider and mobile overflow checks passed; no page errors.')
 browser.close()
