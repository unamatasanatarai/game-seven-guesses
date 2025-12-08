from typing import List, TypedDict
import random
from langgraph.graph import StateGraph, START, END


class GameState(TypedDict):
    name: str
    guesses: List[int]
    attempts: int
    target: int
    max_attempts: int
    low: int
    hi: int


def setup(state: GameState) -> GameState:
    """Setup the board for the guessing game"""
    state["name"] = f"Hey, {state['name']}!"
    state["guesses"] = []
    state["target"] = random.randint(state["low"], state["hi"])
    state["attempts"] = 0
    return state


def guess(state: GameState) -> GameState:
    """take a guess inside the limits"""
    rnd = random.randint(state["low"] + 1, state["hi"] - 1)
    if rnd < state["target"] and state["low"] < rnd:
        state["low"] = rnd
    if rnd > state["target"] and state["hi"] > rnd:
        state["hi"] = rnd

    state["guesses"].append(rnd)
    state["attempts"] = len(state["guesses"])
    return state


def hint(state: GameState) -> GameState:
    """tell me higher or lower"""
    if state["attempts"] == state["max_attempts"]:
        print(f"too bad... the answer was {state['target']}")
        return "exit"

    if state["guesses"][-1] == state["target"]:
        print("WINNER!")
        return "exit"

    if state["guesses"][-1] < state["target"]:
        print("go higher")

    if state["guesses"][-1] > state["target"]:
        print("go lower")

    return "continue"


graph = StateGraph(GameState)
graph.add_node("setup", setup)
graph.add_node("guess", guess)
graph.add_node("hrouter", lambda state: state)

graph.add_edge(START, "setup")
graph.add_edge("setup", "guess")
graph.add_edge("guess", "hrouter")

graph.add_conditional_edges("hrouter", hint, {"continue": "guess", "exit": END})

app = graph.compile()
app.get_graph().draw_mermaid_png(output_file_path="my_graph.png")

answers = app.invoke(
    {"name": "Curiosity", "low": 0, "hi": 9820, "max_attempts": 12},
    {"recursion_limit": 100},
)
print(answers)
