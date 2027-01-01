# Python environment

[Common tools](../README.md)

This shared Python environment provides `esptool` for working with Espressif
chips, including the ESP8266. It requires Python 3.10 or newer with `venv`
available.

From the repository root, create the environment, install its dependencies, and
check the installed version:

```sh
python3 -m venv common/tools/pythonenv/.venv
common/tools/pythonenv/.venv/bin/python -m pip install -r common/tools/pythonenv/requirements.txt
common/tools/pythonenv/.venv/bin/esptool version
```

Run `common/tools/pythonenv/.venv/bin/esptool` directly, or activate the
environment with `. common/tools/pythonenv/.venv/bin/activate` to use `esptool`
from your shell.
