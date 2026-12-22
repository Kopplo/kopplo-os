# Languages for the hub's page

One file per language, such as `sv.json` or `pt-BR.json`: the English text, then the translation.

```json
{ "Integrations": "Integrationer", "Remove {0}?": "Ta bort {0}?" }
```

`python3 tools/page.py --texts` prints every text that can be translated. Texts that are missing are shown in English. Packages have their own translations, see [docs/packages.md](../../docs/packages.md).
