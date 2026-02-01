import pandas as pd
from sklearn.model_selection import train_test_split
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import classification_report

data = pd.read_csv("sample_run.csv")

data["avoid_label"] = data["action"].apply(lambda x: 1 if "AVOID" in x else 0)

X = data[["distance_cm", "left_ir", "right_ir"]]
y = data["avoid_label"]

X_train, X_test, y_train, y_test = train_test_split(X, y, test_size=0.3, random_state=42)

model = LogisticRegression()
model.fit(X_train, y_train)

predictions = model.predict(X_test)

print("=== Obstacle Avoidance Prediction Report ===")
print(classification_report(y_test, predictions))

sample_input = [[15, 1, 0]]
prediction = model.predict(sample_input)

print(f"Prediction for {sample_input}: {'AVOID' if prediction[0] == 1 else 'FORWARD'}")
