import os, sys
import subprocess
import signal
import numpy as np
import cv2

try:
    render_process = subprocess.Popen([".\\abc.exe", sys.argv[1]])

    filename = "preview.raw"
    last_modified = 0

    wrote_preview = False

    cv2.namedWindow("Render Preview")

    while True:
        if os.path.exists(filename):

            modified = os.stat(filename).st_mtime_ns

            if modified != last_modified:
                last_modified = modified

                data = np.fromfile(filename, dtype=np.float64)

                if data.size == 720 * 1280 * 3:

                    image = data.reshape(720, 1280, 3)

                    image = np.clip(image, 0.0, 1.0)
                    image = (image * 255).astype(np.uint8)

                    image_bgr = cv2.cvtColor(image, cv2.COLOR_RGB2BGR)
                    cv2.imshow("Render Preview", image_bgr)

                    wrote_preview = True

        key = cv2.waitKey(1) & 0xFF
        if key == ord("q"):
            break

    

    cv2.destroyAllWindows()

except KeyboardInterrupt:
    render_process.send_signal(signal.CTRL_BREAK_EVENT) # Windows specific
    render_process.wait()

    if wrote_preview:
        cv2.imwrite("output_image.png", image_bgr)