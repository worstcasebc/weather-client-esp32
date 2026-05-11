#pragma once
#include <stdint.h>
#include <stddef.h>

// Holt das Bild von IMAGE_URL und streamt es direkt an das Display.
// Gibt true zurück, wenn exakt IMAGE_SIZE Bytes übertragen wurden.
bool stream_image_to_display();
