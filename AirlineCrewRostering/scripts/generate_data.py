import json
import random


AIRPORTS = ["JFK","LAX","SFO","MKA","TSA"]
AIRCRAFT = ["B737","A320","B777","B787"]
ROLES = ["pilot", "attendant"]

def generate_time(day, hour, minute):
    return {"day": day, "time": f"{hour:02d}:{minute:02d}"}

def create_flight(number):
    dep_airport = random.choice(AIRPORTS)
    possible_arr = []
    for a in AIRPORTS:
        if a != dep_airport:
            possible_arr.append(a)
    arr_airport = random.choice(possible_arr)        
        
    day = random.randint(1, 30)
    hour = random.randint(0, 23)
    duration = random.randint(1, 12)
    
    arr_day = day
    arr_hour = hour + duration
    if arr_hour >= 24:
        arr_hour %= 24
        arr_day += 1

    return {
        "id": f"FL{number:03d}",
        "aircraft": random.choice(AIRCRAFT),
        "from": dep_airport,
        "to": arr_airport,
        "depart": generate_time(day, hour, 0),
        "arrive": generate_time(arr_day, arr_hour, 0)
    }

def create_crew(number):
    return {
        "id": f"C{number:03d}",
        "role": random.choice(ROLES),
        "base": random.choice(AIRPORTS),
        "qualifications": random.sample(AIRCRAFT, k=random.randint(1, 3)),
        "seniority": random.randint(1, 4)
    }

def generate_stream_file(filename, num_flights=10000, num_crew=5000):
    with open(filename, "w") as f:
        f.write('{\n')
        f.write('  "regulations": { "max_duty_hours": 14, "min_rest_hours": 10, "max_flight_hours_monthly": 100 },\n')
        
        
        f.write('  "flights": [\n')
        
        for i in range(1, num_flights + 1):
            flight = create_flight(i)
            json_str = json.dumps(flight)
            f.write("    " + json_str)
            
            if i < num_flights:
                f.write(',\n')
            else:
                f.write('\n')
        
        f.write('  ],\n')
        f.write('  "crew": [\n')
        
        for i in range(1, num_crew + 1):
            crew = create_crew(i)
            json_str = json.dumps(crew)
            f.write("    " + json_str)
            
            if i < num_crew:
                f.write(',\n')
            else:
                f.write('\n')
        
        f.write('  ]\n')
        f.write('}')

if __name__ == "__main__":
    generate_stream_file("../data/test_stress_large.json", num_flights=100000, num_crew=5000)
    print("Created data")
