# Contribute

You don't have to write code to help. In order of how much it helps right now:

1. **Say how an integration works on your device.** Most of the [integrations](docs/integrations.md) are tested only against simulated devices. [Tell us](https://github.com/Kopplo/kopplo-os/issues/new/choose) the model and what was right or wrong, also when everything worked.
2. **Improve a page.** Every integration has a README. If something was missing when you set it up, add it under *Prerequisites* or *Good to know*; the other parts are written by a tool.
3. **Translate.** The [hub's page](web/lang/README.md) and [each package](docs/packages.md#translations) need one file per language.
4. **Write an integration**, by yourself or with your own AI. See below.
5. **Improve the core.** Open an issue first when it is more than a fix, so that no work is wasted.

## An integration, from idea to every hub

1. `python3 tools/new.py integration my_meter "My meter"` makes the folder. [Write a package](docs/packages.md) explains the rest.
2. Look at how Home Assistant does it: same names, same values, the same limits. Use what the maker or an open project has described; copy code only when its license allows it, and say so in `source`.
3. Let `test.json` hold what the device answers, and what the hub shall make of it. No device is needed to run it.
4. Run the checks below.
5. Open a pull request. When it is merged, the package goes to every hub by itself, without new firmware.

You can also keep a package to yourself: install the file on your own hub, without asking us.

## What we look for

- **Light.** The hub is a small board. Ask the device calmly, show the values that people use, and leave out the rest. Everything the hub does costs memory that a home's other integrations need.
- **Simple for the owner.** No file to edit. What the hub can find out by itself is not a question.
- **Safe to be wrong.** A setting that the device does not have, an answer cut off in the middle and a device that is switched off are tested automatically. Values that change equipment have limits.
- **Honest.** The README says whether it has been tried on a real device.
- **Neutral core.** Nothing about a brand, service or country in `components/kopplo_core`.

## The checks

```
cmake -S tests -B build-tests && cmake --build build-tests -j4
./build-tests/kopplo_tests                       # everything, about two minutes
ONLY=my_meter ./build-tests/kopplo_tests package # one package, about a second
python3 tools/pack.py --check
python3 tools/docs.py                            # writes docs/integrations.md
python3 tools/page.py --check                    # after changes in web/
```

GitHub runs the same for every pull request, and builds the firmware.

After a change in what a package shows, let the tests write down its values, and the tool put them in its README:

```
VALUES=/tmp/values.txt ONLY=my_meter ./build-tests/kopplo_tests package
python3 tools/docs.py --values /tmp/values.txt
```

## When Home Assistant changes

Every README says which version of Home Assistant's integration, or which commit of a community one, ours was compared with. Every Monday a workflow looks for changes since then and keeps them in one issue. To take one:

1. Read the change by the link in the issue. Most are about Home Assistant itself and need nothing here.
2. When it is about the device, such as a new value, a new model or a changed address, change our package, its `test.json` and its version.
3. `python3 tools/upstream.py --seen my_meter` notes that ours is up to date again.

What owners report about a device is an issue with the name of the integration. It goes before what has changed in Home Assistant.

## Versions

- A package has a version of its own, `1.2.3`: the last number for a fix, the middle one for something new, the first one when owners must do something. Raise it with every change of the code, or hubs don't notice.
- Ids and keys of values never change. Automations depend on them.
- The hub's version is in `version.txt`. [Releases](docs/releases.md) explains how it reaches the hubs.

## Rules

- Never commit passwords, tokens, serial numbers, or addresses from your own home. Look through recorded answers before you use them in a test.
- Say in the pull request which device you tested with, and what you could not test.
- One thing per pull request.
- Be kind: the [code of conduct](CODE_OF_CONDUCT.md) applies everywhere in the project.
- Contributions are under the Apache 2.0 license.
- A security problem is not reported in public: see [SECURITY.md](SECURITY.md).
