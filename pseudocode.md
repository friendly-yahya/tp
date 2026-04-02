# tp
START

  INCLUDE lcd library
  INCLUDE servo library

  CREATE lcd object  → pins: 12, 11, 5, 4, 3, 2
  CREATE servo object → for the gate

  DEFINE sensor pins:
    gate  → pin 7
    slot1 → pin 8
    slot2 → pin 9

  DEFINE gate positions:
    open   → 90°
    closed → 180°

  --- SETUP (runs once) ---
  attach servo to pin 6
  close the gate at start
  set sensor pins as INPUT
  start lcd (16x2)
  start serial monitor at 9600
  clear lcd

  --- LOOP (runs forever) ---
  read gate sensor  → is there a car waiting ?
  read slot1 sensor → is slot1 taken ?
  read slot2 sensor → is slot2 taken ?

  clear lcd screen

  IF no car at gate:
    show "No Car Detected"
    keep gate closed

  ELSE (car is waiting):
    show "Car Detected"

    IF slot1 is free OR slot2 is free:
      open gate
      IF both free  → show "S1 & S2 Free"
      IF only slot1 → show "Slot1 Free"
      IF only slot2 → show "Slot2 Free"

    ELSE (both slots taken):
      keep gate closed
      show "Parking Full"

  wait 500ms
  repeat loop

END