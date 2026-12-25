import math
import serial
import matplotlib.pyplot as plt

port = "/dev/cu.usbmodem1101"
maxDistance = 400

angles = []
distance = []

for degrees in range(360):
    x = math.radians(degrees)
    d = 200 / max(abs(math.cos(x)), abs(math.sin(x)))
    angles.append(x)
    distance.append(d)

puck = serial.Serial(port, 115200)

chart = plt.subplot(projection="polar")

while True:

    while puck.in_waiting > 0:
        line = puck.readline().decode().strip()

        try:
            parts = line.split(",")
            degree = int(parts[0])
            dist = int(parts[1])
            distance[degree] = dist
        except:
            print(line)

    chart.clear()
    chart.scatter(angles, distance, s=5)
    chart.set_ylim(0, 400)
    plt.pause(0.05)
