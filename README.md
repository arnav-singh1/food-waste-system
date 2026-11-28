# Food Waste & Meal Planning System

A menu-driven C program that helps a café track food waste and plan how much to prepare, supporting **UN SDG 12.3 – halve food waste**.

## Problem Addressed
Cafés often prepare more food than they sell, and the surplus is thrown away. Because waste is rarely measured, the same over-preparation repeats every day. This program records what was prepared and served, calculates waste, and uses past demand to suggest better quantities.

## Features
1. **Add Food Record** – date, food item, portions prepared and served (with validation)
2. **Display All Records**
3. **Daily Waste Summary** – per-item and overall waste for one date
4. **Future Preparation Suggestion** – average past demand + 5% safety buffer
5. **High Waste Report** – lists records with waste above 15%
6. **Exit**

Records are saved to `food_waste_data.csv`, so data is kept between runs.

## Formulas
- Leftover = Prepared − Served
- Waste % = Leftover ÷ Prepared × 100
- Suggested portions = Average served × 1.05 (rounded up)

## Files
| File | Purpose |
|---|---|
| `food_waste.c` | Source code (fully commented) |
| `food_waste_data.csv` | Dataset (20 sample records, 5 days × 4 items) |
| `README.md` | This file |

## How to Compile and Run
```bash
gcc -Wall -Wextra -o food_waste food_waste.c
./food_waste
```
On Windows (MinGW): `gcc food_waste.c -o food_waste.exe` then `food_waste.exe`.
Run the program from the folder containing `food_waste_data.csv`.

## Dataset
`date,food,prepared,served` – date as DD/MM/YYYY; food is Pizza, Pasta, Cold Coffee or Burger; quantities are whole portions. The sample data is self-created for demonstration.

## Input Validation
- Menu and quantity inputs must be numbers (letters are rejected, no infinite loop)
- Dates must be real DD/MM/YYYY dates
- Portions cannot be negative, and served cannot exceed prepared
- Food name search is case-insensitive
- Text input is length-limited to prevent buffer overflow

## SDG Mapping
| SDG | Contribution |
|---|---|
| **SDG 12 – Responsible Consumption and Production** (Target 12.3) | Measures and reduces food waste |
| **SDG 2 – Zero Hunger** | Efficient use of food resources |
| **SDG 13 – Climate Action** | Less landfill waste means less methane |

## Possible Future Improvements
- Weekday-based demand prediction
- More food items added from a menu file
- Export of weekly waste reports

## Repository
https://github.com/arnav-singh1/food-waste-system

## Team
- Group name: **Food Waste Reduction and Meal Planning System**
- Members:
  - Sristi Singh – 590036481
  - Arnav Singh – 590036762
  - Dhwani Jindal – 590037096
  - Charit Madan – 590037152
  - Awes – 590037218
