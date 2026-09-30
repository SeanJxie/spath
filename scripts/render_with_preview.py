import os, sys
import subprocess
import numpy as np
import cv2

subprocess.Popen([".\\abc.exe", sys.argv[1]])

filename = "preview.raw"
last_modified = 0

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

    if cv2.waitKey(1) & 0xFF == ord("q"):
        break

    if cv2.getWindowProperty("Render Preview", cv2.WND_PROP_VISIBLE) < 1:
        break

cv2.imwrite("output_image.png", image_bgr)

cv2.destroyAllWindows()