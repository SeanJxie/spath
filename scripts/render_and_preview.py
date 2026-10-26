import os, sys
import subprocess
import signal
import time

import numpy as np
import cv2

GAMMA = 2.2
PREVIEW_FILENAME = f"preview_{time.time_ns()}.raw"

def end(image_to_save):
    cv2.destroyAllWindows()
    
    render_process.send_signal(signal.CTRL_BREAK_EVENT) # Windows specific
    render_process.wait()
    if wrote_preview:
        cv2.imwrite(output_filename, image_to_save)

    os.remove(PREVIEW_FILENAME)
    
    print("\nEnded preview. Render stopped (if incomplete). Preview saved.\n")

try:
    spath_input_file = sys.argv[1]
    image_width = 0
    image_height = 0
    image = np.zeros((image_height, image_width, 3))
    output_filename = "NO_NAME.png"
    render_mode = "DEFAULT"
    with open(spath_input_file, "r") as f:
        for line in f.readlines():
            if line.strip() != "":
                tokens = line.split()
                keyword = tokens[0]
                if keyword == "IMAGE_DIMENSIONS":
                    image_width = int(tokens[1])
                    image_height = int(tokens[2])
                elif keyword == "OUTPUT_FILE":
                    output_filename = tokens[1]
                elif keyword == "RENDER_MODE":
                    render_mode = tokens[1]

    
    last_modified = 0
    wrote_preview = False

    # creates a separate process group for spath.exe so the signal.CTRL_BREAK_EVENT signal targets only that process
    render_process = subprocess.Popen([".\\spath.exe", spath_input_file, PREVIEW_FILENAME],
        creationflags=subprocess.CREATE_NEW_PROCESS_GROUP
    )

    cv2.namedWindow("Render Preview") # create and open empty window

    while 1:
        if os.path.exists(PREVIEW_FILENAME):
            modified = os.stat(PREVIEW_FILENAME).st_mtime_ns

            if modified != last_modified:
                last_modified = modified
                data = np.fromfile(PREVIEW_FILENAME, dtype=np.float64)

                if data.size == image_height * image_width * 3:
                    image = data.reshape(image_height, image_width, 3)

                    image = np.clip(image, 0.0, 1.0)               # clamp any outliers
                    if render_mode == "DEFAULT":
                        image = np.power(image, 1.0 / GAMMA)       # gamma correction
                    image = (image * 255).astype(np.uint8)         # convert to 0-255 RGB
                    image = cv2.cvtColor(image, cv2.COLOR_RGB2BGR) # convert to BGR to be viewed with opencv

                    cv2.imshow("Render Preview", image)
                    
                    wrote_preview = True

        if cv2.waitKey(1) & 0xFF == ord("q") or cv2.getWindowProperty("Render Preview", cv2.WND_PROP_VISIBLE) < 1:
            break

    end(image)

except KeyboardInterrupt:
    end(image)
