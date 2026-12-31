#!/usr/bin/env python3
"""The knee swings as far as the thigh of the person contracts."""

import time

from horus_commander import Horus

with Horus() as horus:
    horus.select('S01', create=True)
    horus.calibrate('/human/emg', 'mvc')  # the person contracts as hard as possible

    with horus.program('exo', name='knee_follows_emg') as exo:
        exo.run('home')
        swing = exo.start('swing')
        end = time.monotonic() + 15.0
        while swing.running and time.monotonic() < end:
            # an error when the data stops: the devices then stop in order
            muscles = horus.read('/human/emg/muscle_activation', max_age=0.5).activations
            exo.set({'amplitude': 0.3 * min(1.0, muscles[0].activation)})
            time.sleep(0.1)
        horus.mark('the loop is over')
        swing.cancel()
        exo.run('home')

    print(horus.trial)
