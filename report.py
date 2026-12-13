import pandas as pd

s = pd.read_csv("session.csv", parse_dates=["signed_in", "signed_out"])
h = pd.read_csv("help_session.csv", parse_dates=["req_time", "start_time", "end_time"])

start = input("Start date (YYYY-MM-DD): ")
end = input("End date (YYYY-MM-DD): ")

s = s[(s["signed_in"].dt.strftime("%Y-%m-%d") >= start) & (s["signed_in"].dt.strftime("%Y-%m-%d") <= end)]
h = h[h["session_id"].isin(s["id"])]
answered = h[h["start_time"].notna()].copy()
abandoned = h[h["start_time"].isna()]

s["hours"] = (s["signed_out"] - s["signed_in"]).dt.total_seconds() / 3600
s["day"] = s["signed_in"].dt.date
print("\n== Station use ==")
print(s.groupby(["day", "station"])["hours"].agg(["count", "sum"]).round(1))

answered["wait"] = (answered["start_time"] - answered["req_time"]).dt.total_seconds() / 60
answered["help"] = (answered["end_time"] - answered["start_time"]).dt.total_seconds() / 60
print("\n== Avg wait per hour (min) ==")
print(answered.groupby(answered["req_time"].dt.hour)["wait"].mean().round(1))

print("\n== Abandonment ==")
print(len(abandoned), "of", len(h), "requests")

print("\n== Time lost waiting (min) ==")
print(round((abandoned["end_time"] - abandoned["req_time"]).dt.total_seconds().sum() / 60))

print("\n== Tutor load (min) ==")
print(answered.groupby("tutor")["help"].agg(["count", "sum"]).round(0))

print("\n== Help per visit ==")
print(h.groupby("session_id").size().reindex(s["id"], fill_value=0).value_counts().sort_index())
