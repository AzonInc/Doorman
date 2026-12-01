"""ESPHome's built-in captive portal with the Doorman web page.

Everything except captive_index.h comes from the installed ESPHome version.
Files in this directory replace the built-in files of the same name.
"""

from importlib.machinery import SourceFileLoader
from importlib.resources.readers import MultiplexedPath
from pathlib import Path
import sys
from types import SimpleNamespace

from esphome.loader import CORE_COMPONENTS_PATH

_OVERLAY_PATH = Path(__file__).parent
_CORE_PATH = CORE_COMPONENTS_PATH / "captive_portal"

# Without this check, a rename in ESPHome would silently bring back the stock page.
if not (_CORE_PATH / "captive_index.h").is_file():
    raise ImportError(
        "ESPHome's captive_portal no longer contains captive_index.h, "
        "the Doorman captive portal needs to be adapted"
    )

# Source files: ours take precedence over the built-in ones.
__spec__.loader.get_resource_reader = lambda _: SimpleNamespace(
    files=lambda: MultiplexedPath(_OVERLAY_PATH, _CORE_PATH)
)

# Python: run the built-in component inside this module (schema, to_code, ...).
__path__.append(str(_CORE_PATH))
SourceFileLoader(__name__, str(_CORE_PATH / "__init__.py")).exec_module(
    sys.modules[__name__]
)
