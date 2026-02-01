import pandas as pd
import matplotlib.pyplot as plt

data = pd.read_csv("sample_run.csv")

print("Robot Sensor Data Preview:")
print(data.head())

plt.figure()
plt.plot(data["time_ms"], data["distance_cm"])
plt.title("Distance Sensor Readings Over Time")
plt.xlabel("Time (ms)")
plt.ylabel("Distance (cm)")
plt.grid(True)
plt.show()

avoid_events = data[data["action"].str.contains("AVOID")]
print(f"Obstacle avoidance events: {len(avoid_events)}")
print("Average distance during avoidance:", avoid_events["distance_cm"].mean())
