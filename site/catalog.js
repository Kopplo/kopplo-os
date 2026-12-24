const list = document.getElementById('list'), items = [...list.children], count = document.getElementById('count'), form = document.getElementById('find');
const plain = s => s.toLowerCase().normalize('NFD').replace(/[\u0300-\u036f]/g, '');
const texts = items.map(i => plain(i.textContent + ' ' + i.dataset.words));
function show() {
  const words = plain(form.text.value).split(/\s+/).filter(Boolean), {category, country, way} = Object.fromEntries(new FormData(form));
  let n = 0;
  items.forEach((item, i) => {
    const d = item.dataset, ok = words.every(w => texts[i].includes(w)) && (!category || d.category === category) &&
      (!country || !d.countries || d.countries.split(' ').includes(country)) && (!way || d.way === way);
    item.hidden = !ok; n += ok;
  });
  count.textContent = n ? n + ' of ' + items.length : 'Nothing found. MQTT, ESPHome, OCPP, SunSpec and Webhook reach many more devices, or wish for one on GitHub.';
}
form.addEventListener('input', show);
form.addEventListener('submit', e => e.preventDefault());
form.hidden = false; show();
