LOCATIONS = {
    "library":               "head to Block F, first floor.",
    "administration":        "it is at the Right of basketball court.",
    "canteen":               "it is at Block E, first floor.",
    "principal":             "you can meet him at Block E, second floor.",
    "auditorium":            "it is at Block F, top floor.",
    "seminar hall":          "it is at Block E, top floor.",
    "research hall":         "it is at Block F, top floor.",
    "electronics department":"it is at Block E, third floor.",
    "computer department":   "it is at Block F, third floor.",
    "reception":             "it is at Block F, first floor.",
}

def guide_visitor(input_text: str) -> str:
    text = input_text.lower()
    for keyword, location in LOCATIONS.items():
        if keyword in text:
            return location
    return "Please go to reception. Block F, first floor."
