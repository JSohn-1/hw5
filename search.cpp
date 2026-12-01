/*
 * STUDENT CODE - EDIT THIS FILE
 */

#include "search.h"

#include <algorithm>
#include <queue>
#include <vector>

struct RobotEntry {
  int robot;
  int signal;
  int position;
  unsigned long long version;
};

struct RobotCompare {
  bool operator()(const RobotEntry& a, const RobotEntry& b) const {
    if (a.signal != b.signal) return a.signal < b.signal;

    if (a.position != b.position) return a.position > b.position;

    return a.robot > b.robot;
  }
};

Search::Search(Mothership& mothership)
    : mothership(mothership), seafloorSurvey(mothership.getRobotCount()) {}

SearchResult Search::findShipwreck() {
  const int n = mothership.getRobotCount();

  if (n == 0) return SearchResult{false, Location{}};

  std::vector<int> lastSafe(n, TETHER_LENGTH);

  for (const Location& abyss : mothership.getAbysses()) {
    if (abyss.robot >= 0 && abyss.robot < n) {
      lastSafe[abyss.robot] =
          std::min(lastSafe[abyss.robot], abyss.segment - 1);
    }
  }

  std::priority_queue<RobotEntry, std::vector<RobotEntry>, RobotCompare>
      frontier;

  std::vector<unsigned long long> versions(n, 0);

  auto addRobot = [&](int robot) {
    int position = mothership.getRobotPosition(robot);

    if (position >= lastSafe[robot]) return;

    ++versions[robot];

    frontier.push(RobotEntry{
        robot, seafloorSurvey.getSignalStrength(Location{robot, position}),
        position, versions[robot]});
  };

  for (int robot = 0; robot < n; ++robot) addRobot(robot);

  while (!frontier.empty()) {
    RobotEntry entry = frontier.top();
    frontier.pop();

    const int robot = entry.robot;
    const int position = mothership.getRobotPosition(robot);

    if (entry.version != versions[robot]) continue;

    if (position != entry.position) continue;

    if (position >= lastSafe[robot]) continue;

    if (mothership.getActiveRobot() != robot) mothership.switchToRobot(robot);

    bool foundDebris = false;

    for (int batch = 0; batch < 5; ++batch) {
      int before = mothership.getRobotPosition(robot);

      if (before >= lastSafe[robot]) break;

      int distance = lastSafe[robot] - before;

      DriveResult result = mothership.driveActiveRobot(
          std::min(MAX_SEGMENTS_PER_DRIVE, distance));

      if (result.reason == DriveStopReason::ShipwreckFound) {
        return SearchResult{
            true, Location{robot, mothership.getRobotPosition(robot)}};
      }

      if (result.reason == DriveStopReason::DebrisFound) {
        int debrisPosition = mothership.getRobotPosition(robot);

        seafloorSurvey.recordDebris(Location{robot, debrisPosition});

        for (int offset = -1; offset <= 1; ++offset) {
          int affected = (robot + offset + n) % n;
          addRobot(affected);
        }

        foundDebris = true;
        break;
      }

      if (mothership.getRobotPosition(robot) == before) break;
    }

    if (!foundDebris) addRobot(robot);
  }

  return SearchResult{false, Location{}};
}
