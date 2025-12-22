import json
import random
from datetime import datetime, timedelta


def generate_time(day, hour, minute):
    return {"day": day, "time": f"{hour:02d}:{minute:02d}"}

def generate_airline_data(num_flights, num_crew):
    aircrafts = ["B737","A320","B777","B787"]
    airports = ["JFK","LAX","SFO","MKA","TSA"]
    role = ["pilot","attendent"]

    data = {
        "flights":[],
        "crew":[],
        "regulations": {
            "max_duty_hours": 14,
            "min_rest_hours": 10,
            "max_flight_hours_monthly": 100
        }
    }
    for i in range(1, num_flights+1):
        dep_airport = random.choice(airports)
        possible_arr = []
        for a in airports:
            if a != dep_airport:
                possible_arr.append(a)
        arr_airport = random.choice(possible_arr)

        day = random.randint(1, 30)
        hour = random.randint(0,23)
        travel_time = random.randint(1,12)

        arr_day = day
        arr_hour = hour + travel_time
        if arr_hour >= 24:
            arr_hour = arr_hour%24
            arr_day+=1
        flight = {
            "id" : f"FL{i:03d}",
            "aircraft" : random.randint(aircrafts),
            "from" : dep_airport,
            "to" : arr_airport,
            "depart" : generate_time(day,hour,0),
            "arrive" : generate_time(arr_day, arr_hour, 0)
        }
        data["flights"].append(flight)

    for i in range(1, num_crew + 1):
        crew_member = {
            "id": f"C{i:03d}",
            "role": random.choice(role),
            "base": random.choice(airports),
            "qualifications": random.sample(aircraft, k=random.randint(1, 3)),
            "seniority": random.randint(1, 4)
        }
            data["crew"].append(crew_member)
    
    return data


if __name__ == "__main__":
    with open("../data/test_stress.json", "w") as f:
        json.dump(enerate_large_dataset(100, 50), f, indent=2)
    print("Test data generated in data/test_stress.json")



    
