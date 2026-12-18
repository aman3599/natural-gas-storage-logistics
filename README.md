# CommodityFlow — natural gas storage and transportation economics

[![C++ Build and Tests](https://github.com/aman3599/natural-gas-storage-logistics/actions/workflows/ci.yml/badge.svg)](https://github.com/aman3599/natural-gas-storage-logistics/actions/workflows/ci.yml)

An early-stage personal research prototype in C++17 exploring how physical constraints affect the economics of temporal and regional gas price spreads. My interest comes from trading energy derivatives and modelling battery storage in US power markets. My computer science degree included C++ coursework and projects; most of my professional quantitative work has been in Python. This project is a way to connect that academic programming foundation with practical market modelling. The initial implementation was developed with AI assistance. All inputs are synthetic; this is not a production system or a trading recommendation.

## Run

Requires a C++17 compiler and CMake 3.16+; no third-party libraries.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/commodityflow data/forward_curve.csv results
```

The executable writes storage and transport CSVs. The curve file is ordered by period; periods are equally spaced. Route and facility assumptions are in `src/main.cpp`. Core calculations are in `src/model.cpp`; `tests/test.cpp` checks hand-calculated examples, feasibility, terminal inventory, outages and invalid input.

## Method


### Storage

**Dispatch rules:**
- Start with empty inventory.
- **Buy:** Price ≤ $3.10/MMBtu.
- **Sell:** Price ≥ $4.00/MMBtu.
- **Hold:** Otherwise.
- Override thresholds when necessary to ensure the facility is emptied by the end of the valuation horizon.

**Model parameters:**

| Parameter | Value |
|---|---:|
| Storage capacity | 100,000 MMBtu |
| Injection limit | 25,000 MMBtu/period |
| Withdrawal limit | 25,000 MMBtu/period |
| Transaction cost | $0.05/MMBtu |
| Discount rate | 0.4% per period |


For signed inventory change q<sub>t</sub> (positive for injection,
negative for withdrawal), the cash flow is:

**CF<sub>t</sub> = −P<sub>t</sub> × q<sub>t</sub> − f × |q<sub>t</sub>|**

Discounted cash flow:

**DCF<sub>t</sub> = CF<sub>t</sub> / (1 + r)<sup>t</sup>**

This is a feasible heuristic, not an optimal intrinsic valuation.

### Transportation

**Allocation rules:**
- Rank independent direct routes by delivered cost (origin price + tariff).
- Allocate positive-margin volume up to route capacity and remaining destination demand.

**Route parameters:**

| Route | Origin Price ($/MMBtu) | Tariff ($/MMBtu) | Capacity (MMBtu) |
|---|---:|---:|---:|
| A | 2.50 | 0.35 | 60,000 |
| B | 3.00 | 0.25 | 80,000 |

**Destination parameters:**
- **Destination price:** $4.50/MMBtu
- **Demand ceiling:** 100,000 MMBtu

**Outage scenario:** Set Route A's capacity to zero.

The greedy allocation rule is optimal for this restricted single-destination, independent-route model, but not for a general transportation network.


## Example results

| Scenario | Result (USD) |
|---|---:|
| Baseline storage discounted cash flow | 95,468.00 |
| Parallel price decline of $0.50/MMBtu | 96,255.34 |
| Baseline transport profit | 149,000.00 |
| Route A outage transport profit | 100,000.00 |

The outage reduces profit by $49,000 because cheap supply is lost and replacement capacity is limited. A parallel price decline leaves undiscounted spreads unchanged in this example; earlier purchases become cheaper and later sales earn less, increasing discounted cash flow slightly. The storage schedule is unchanged in this particular scenario. Results are illustrative, not market valuations.

## Research roadmap

- **V0.1 (current):** deterministic threshold dispatch, direct-route allocation, scenarios and basic tests.
- **V0.2 (planned):** formulate the Bellman recursion, implement backward induction, compare optimal intrinsic value with the baseline, test inventory-grid convergence.
- **V0.3 (planned):** represent shared pipelines as a directed graph, implement minimum-cost flow, investigate congestion and incremental capacity value.
- **Later:** explore stochastic prices and extrinsic value, inventory-dependent rates and joint space-time optimization. Investigate funding and interest-rate sensitivity, then FX exposure for international flows with different settlement currencies. These are research questions, not implemented features.

## Limitations

No live data, losses, fixed reservation fees, pressure constraints, shared pipeline edges, stochastic valuation or joint optimization. Discounting is fixed; explicit inventory financing and FX risk are not modelled. Thresholds are illustrative rather than calibrated. The two modules are independent. The initial code was generated with AI assistance; the roadmap is intended for hands-on review, validation and extension.
