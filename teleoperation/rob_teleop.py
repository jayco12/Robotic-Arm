import cv2
import mediapipe as mp
import serial
import time

from mediapipe.tasks import python
from mediapipe.tasks.python import vision

PORT = "/dev/cu.usbserial-110"

esp32 = serial.Serial(PORT, 115200, timeout=0)
time.sleep(2)

options = vision.HandLandmarkerOptions(
    base_options=python.BaseOptions(
        model_asset_path="hand_landmarker.task"
    ),
    running_mode=vision.RunningMode.VIDEO,
    num_hands=1
)

detector = vision.HandLandmarker.create_from_options(
    options
)

cap = cv2.VideoCapture(0)

deadzone = 0.10
last_send = 0

try:

    while cap.isOpened():

        success, frame = cap.read()

        if not success:
            break

        frame = cv2.flip(frame, 1)

        rgb = cv2.cvtColor(frame, cv2.COLOR_BGR2RGB)

        image = mp.Image(
            image_format=mp.ImageFormat.SRGB,
            data=rgb
        )

        result = detector.detect_for_video(
            image,
            int(time.monotonic() * 1000)
        )

        h, w, _ = frame.shape

        command = ""

        if result.hand_landmarks:

            hand = result.hand_landmarks[0]
            palm = hand[9]

            x = palm.x - 0.5
            y = 0.5 - palm.y

            if x > deadzone:
                command += "R"

            elif x < -deadzone:
                command += "L"

            if y > deadzone:
                command += "U"

            elif y < -deadzone:
                command += "D"

            for lm in hand:

                cv2.circle(
                    frame,
                    (int(lm.x*w), int(lm.y*h)),
                    4,
                    (0, 255, 0),
                    -1
                )

        now = time.monotonic()

        if command and now - last_send >= 0.05:
            esp32.write(command.encode())
            last_send = now

        cv2.rectangle(
            frame,
            (int(w*0.4), int(h*0.4)),
            (int(w*0.6), int(h*0.6)),
            (255, 255, 0),
            2
        )

        cv2.putText(
            frame,
            command or "HOLD",
            (20, 40),
            cv2.FONT_HERSHEY_SIMPLEX,
            1,
            (0, 255, 0),
            2
        )

        print("Command:", command or "HOLD", flush=True)
        time.sleep(0.01)

finally:
    cap.release()
    detector.close()
    esp32.close()