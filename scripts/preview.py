'''
Listens for snapshot file updates, then reads raw image data
to disk by spath during rendering and displays it.

'''

import os
import sys

import numpy as np
import pygame as pg

SNAPSHOT_FILEPATH = sys.argv[1]
IMAGE_WIDTH = int(sys.argv[2])
IMAGE_HEIGHT = int(sys.argv[3])

last_modified = -1

def scale_to_fit(original_surface, max_width, max_height):
    original_width, original_height = original_surface.get_size()

    scale = min(max_width / original_width, max_height / original_height)
    
    new_width = int(original_width * scale)
    new_height = int(original_height * scale)
    
    return pg.transform.scale(original_surface, (new_width, new_height))

# Pygame mainloop

pg.init()
pg.display.set_caption("Spath Render Preview")

main_surface = pg.display.set_mode((600, 600), pg.RESIZABLE)
image_surface = pg.Surface((0, 0))

running = True
while running:
    for event in pg.event.get():
        if event.type == pg.QUIT:
            running = False
        
        if event.type == pg.KEYDOWN:
            if event.key == pg.K_ESCAPE:
                running = False

        # On resize, we maintain the aspect ratio by keeping the largest
        # dimension and scaling the other
        if event.type == pg.WINDOWRESIZED:
            if last_modified != -1:
                image_surface = scale_to_fit(image_surface, event.x, event.y)

    # Check for file change by modified time
    try:
        modified = os.path.getmtime(SNAPSHOT_FILEPATH)
        if modified != last_modified:
            last_modified = modified
            
            image_data = np.fromfile(SNAPSHOT_FILEPATH, dtype=np.uint8)
            image = image_data.reshape(IMAGE_HEIGHT, IMAGE_WIDTH, 3)
            image = np.swapaxes(image, 0, 1) # for pygame compatibility
            image_surface = pg.surfarray.make_surface(image)
            image_surface = scale_to_fit(image_surface, *main_surface.get_size())

    except FileNotFoundError:
        pass

    except ValueError:
        pass

    # Draw image
    screen_shape = main_surface.get_size()
    image_shape = image_surface.get_size()

    # Center
    main_surface.blit(
        image_surface, 
        (
            screen_shape[0] * 0.5 - image_shape[0] * 0.5, 
            screen_shape[1] * 0.5 - image_shape[1] * 0.5
        )
    )

    pg.display.update()

