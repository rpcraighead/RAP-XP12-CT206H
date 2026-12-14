# RAP XP12 · CT206H G1000 ground test
## 0.2.0 beta · X-Plane 12.4.4 · Linux x86-64

An isolated copy of the activated v0.1 aircraft received the v0.2 upgrade. The installer left the flight model and cockpit files unchanged. A separate test plugin recorded X-Plane data and operated simulator controls. It is excluded from the download.

### Cold start and preheat

Both starts began at 15 °C ambient and 15 °C cylinder temperature, with clean plugs and the engine stopped. The first start used no preheat. The second followed a reload, plug cleaning and simulated preheat.

| Reading at starter engagement | Cold | Preheated |
|---|---:|---:|
| Starter torque ratio | 0.424 | 0.489 |
| Fuel introduction setting, seconds | 6.750 | 5.014 |
| First combustion sample after starter, seconds | 0.55 | 0.45 |
| First sample above 470 RPM, seconds | 1.47 | 1.43 |

Both engines continued running after starter release. The fuel introduction setting is an X-Plane parameter, not elapsed cranking time. RAP returns it to baseline at ignition. Sampling was approximately every 0.1 seconds. Two starts cannot establish a repeatable timing improvement. Subzero operation was tested only in the standalone model.

### Preflight, history and maintenance

- All six inspection rows accepted clicks on the stationary test aircraft. The panel rejected service while the engine was running.
- Following a rich idle and shutdown, reloading the aircraft retained one start and 1.1% plug deposits. The inspection checklist reset. Cleaning cleared the deposits and incremented the service count.
- A synthetic log in the isolated copy supplied 821 lifetime hours, 45% wear and 78% fouling. RAP flagged the spark plugs and prevented their approval. The X-Plane maximum power parameter varied under the fouling model. Cleaning restored it to 96.4% of baseline, consistent with remaining wear. Overhaul restored 100% and zeroed time since overhaul while retaining 821 lifetime hours. These are configuration ratios, not measurements of shaft horsepower.
- No synthetic history is installed on the owner's aircraft. Use a separate test copy when evaluating maintenance actions.

### Regression tests and limits

The standalone test covers preheat, rich idle, clearing, wear under stress, log round trip, malformed records and maintenance lockouts. Run `g++ -std=c++17 ConditionTest.cpp -o condition-test && ./condition-test` in the pack directory. Installer tests cover fresh installation, repeat installation, rollback on a simulated write failure, changed-file protection, upgrade from v0.1, restoration and log preservation.

This release has ground-test coverage. The enclosed cruise report is from v0.1. Airborne performance with wear or deposits, extreme weather starts, long-term durability and interactions with other engine management plugins remain unverified. These rates are simulation assumptions. No real aircraft procedures or service intervals are implied.
