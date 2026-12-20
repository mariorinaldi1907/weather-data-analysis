# Weather Data Analysis (C++)

A command-line tool that turns 40 years of hourly European temperature data into candlestick summaries, text-based charts and a simple linear-regression forecast.

```
      Date      Open      High       Low     Close
      1980         0    23.054    -3.612   8.70978
      1981   8.70978    23.579    -6.533   8.63427
      1982   8.63427    23.859    -7.184    9.2018
      ...
```

## Features

- Loads about 350,000 hourly readings (1980–2019) for 28 European countries from CSV
- **Candlestick data** per country, by month or by year:
  - Open: the previous period's average (0 for the first period)
  - Close: this period's average
  - High / Low: the extremes within the period
- **Text-based candlestick plot** drawn in the terminal, with year labels
- **Filter and plot:** pick a country, a date range and a temperature range, and plot the matching readings as bars
- **Prediction:** fit a least-squares line to a date range and extend it a chosen number of days ahead
- Menu-driven interface that copes with invalid input (non-numbers, unknown options, end of input)

## Run it

You need a C++17 compiler (clang or g++) and `make`.

```bash
make        # builds ./weatherAnalysis and unpacks data.csv from data.csv.gz
./weatherAnalysis
```

Example session (options are typed at the prompts):

```
1                 # candlestick data
GB_temperature    # country column
yearly            # or monthly
```

Country names are the CSV column headers, for example `GB_temperature`, `DE_temperature` or `FR_temperature`. Dates use the `yyyy-mm-dd` format.

## Project structure

| File | Responsibility |
|------|----------------|
| `CSVReader` | Reads the CSV into rows of strings |
| `WeatherEntry` | One timestamped temperature reading |
| `WeatherData` | Stores the readings, filters them by country and date, and computes candlesticks |
| `CandlestickData` | One open / high / low / close record |
| `TextPlotter` | Draws candlestick, bar and line plots as text |
| `WeatherApp` | The menu, user input and linear regression |

## Data

`data.csv.gz` holds hourly temperatures from the [Open Power System Data weather dataset](https://data.open-power-system-data.org/weather_data/), based on the NASA MERRA-2 reanalysis and released under CC BY 4.0. It is compressed to stay under GitHub's file size limit, and `make` unpacks it.

## What I learned

- Splitting a program into small classes with one job each, instead of one large `main`
- Loading and aggregating a 70 MB CSV in C++ with the standard library only
- Turning numbers into readable terminal charts by scaling values to rows

## Background

Built for the Object-Oriented Programming module of my BSc Computer Science (University of London).
