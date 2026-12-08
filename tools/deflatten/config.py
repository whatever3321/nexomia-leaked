import os

DEFAULT_IMAGE = os.path.join(
    os.environ.get("APPDATA", r"C:\Users\Default\AppData\Roaming"),
    "win.nexomia", "Bin", "Injector.exe")


def image_path():
    return os.environ.get("NEXOMIA_INJECTOR") or DEFAULT_IMAGE


def work_dir():
    d = os.environ.get("NEXOMIA_WORK") or os.path.join(os.getcwd(), "deflatten-work")
    os.makedirs(d, exist_ok=True)
    return d


def work_file(name):
    return os.path.join(work_dir(), name)
