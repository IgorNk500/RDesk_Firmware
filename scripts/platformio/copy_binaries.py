# srcipts/platformio/copy_binaries.py
# PlatformIO external script

import os
from shutil import copy

# Load "env" variable from PlatformIO framework
Import("env") # type: ignore

# Project confing (platformio.ini)
config = env.GetProjectConfig() # type: ignore

# Output filename constructor
FILENAME = config.get("common", "output_format")

def copy_binary(source, target, env):
    # Copy one binary for one target
    print("copy_binaries.py: copying binary for {}".format(env.subst("$PIOENV")))

    original = str(target[0])

    # Environment name
    env_name = env.subst("$PIOENV")

    # Output dir
    out = env.subst(os.path.join("$PROJECT_DIR", "out"))

    if not os.path.exists(out):
        os.makedirs(out)

    # Construct path
    dest = os.path.join(out, FILENAME.format(
            env=env_name,
            project_name=config.get("platformio", "name"), version=config.get("common", "version")
        ))

    # Copy binary
    copy(original, dest)
    print(f"copy_binaries.py: {os.path.basename(original)} copied to {out} for {env_name} environment:")
    print(f"copy_binaries.py: {dest}")


# Register handler
env.AddPostAction("$BUILD_DIR/${PROGNAME}.bin", copy_binary) # type: ignore
