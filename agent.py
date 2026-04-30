import random

class TaskDecompositionAgent:
    def decompose(self, mission):
        print(f"[Decompose] Mission: {mission}")
        return [
            {"id": 0, "target": (2,2)},
            {"id": 1, "target": (6,6)},
            {"id": 2, "target": (9,9)}
        ]

class DecisionAgent:
    def decide(self, usvs, tasks):
        print("[Decision] Assigning tasks...")
        decisions = []
        for task in tasks:
            usv = random.choice(usvs)
            decisions.append((task["id"], usv["id"]))
        return decisions

class ConflictAgent:
    def resolve(self, decisions):
        print("[Conflict] Resolving conflicts...")
        seen = {}
        resolved = []
        for t, u in decisions:
            if u not in seen:
                seen[u] = True
                resolved.append((t,u))
        return resolved

if __name__ == "__main__":
    usvs = [{"id":0}, {"id":1}, {"id":2}]
    mission = "Search area with 3 USVs"

    decomposer = TaskDecompositionAgent()
    decision = DecisionAgent()
    conflict = ConflictAgent()

    tasks = decomposer.decompose(mission)
    decisions = decision.decide(usvs, tasks)
    final_plan = conflict.resolve(decisions)

    print("Final Plan:", final_plan)
