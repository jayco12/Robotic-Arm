import mujoco
import mujoco.viewer
import math
import time

model = mujoco.MjModel.from_xml_path(
    "robots.xml"
)

data = mujoco.MjData(model)

with mujoco.viewer.launch_passive(
    model, data
) as viewer:

    start = time.monotonic()

    while viewer.is_running():

        t = time.monotonic() - start

        data.ctrl[0] = 0.5 * math.sin(t)
        data.ctrl[1] = 0.6 + 0.2 * math.sin(t)
        data.ctrl[2] = 0.8 + 0.3 * math.cos(t)

        mujoco.mj_step(model, data)

        viewer.sync()

        time.sleep(model.opt.timestep)