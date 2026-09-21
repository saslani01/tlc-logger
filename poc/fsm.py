import time
from config import STATION_ID
from card_reader import read
import session

## events
    # 0: hold the button (done by the student)
    # 1: press the button (done by the student)
    # 2: tap the card (done by the tutor)

## states
    # NULL
    # SIGNED_IN
    # HELP_REQ
    # HELP_ACK

## colors
    # OFF
    # GREEN
    # RED
    # BLUE
    # PURPLE

INITIAL_STATE = "NULL"

# color, vibrations
FEEDBACK = {
    "NULL": ("OFF", 0),
    "SIGNED_IN": ("GREEN", 1),
    "HELP_REQ": ("RED", 2),
    "HELP_ACK": ("BLUE", 1),
    "LOADING": ("PURPLE", 0) # this is not really a state (node) in the fsm
}

def update_color_and_vibrate(state):
    color, times = FEEDBACK[state]
    print("led:", color, "buzz:", times)

def now():
    return time.strftime("%m.%d.%Y %H:%M:%S") # this format will change for actual implementation

# handlers below show the action corresponding to a transition).
    # time sync needs wifi
    # handler only run if time synced
    # wifi is needed for on sign out
# as you can see, there are only 6 valid transitions. For an invalid transition, nothing happens

def on_sign_in():
    session.id = f"{STATION_ID}_{time.time_ns()}"
    session.signed_in_time = now()
    session.signed_out_time = None
    session.tutor = None
    session.help_req_time = None
    session.help_cancel_time = None
    session.help_ack_time = None
    session.help_finish_time = None
    session.help_sessions = []

# even though blocking, we set a time out
def on_sign_out():
    session.signed_out_time = now()
    if not session.is_wifi:
        update_color_and_vibrate("LOADING")
    
        ## -- simulation only -- ##

        session.connect_wifi(input("[SIMULATION] no wifi at db write, should the retry succeed? (y/n) ->").strip().lower() == "y")        

        ## -- simulation only -- ##
        
    # one transaction, the session row and its help rows go together or not at all
    
    if session.is_wifi:
        # this and other i/o should definitely have time out
        print("[DB] write to session table", session.id, STATION_ID, session.signed_in_time, session.signed_out_time)
        for help_session in session.help_sessions:
            print("[DB] write to help_session table (incremental help_session_id)", session.id, help_session) 
     
    session.help_sessions = []
    
def on_request_help():
    session.help_req_time = now()

def on_cancel_help():
    session.help_cancel_time = now()
    session.help_sessions.append({
        "req_time": session.help_req_time,
        "start_time": None,
        "tutor": None,
        "end_time": session.help_cancel_time,
    })
    
def on_ack_help():
    session.help_ack_time = now()
    session.tutor = read()

def on_finish_help():
    session.help_finish_time = now()
    session.help_sessions.append({
        "req_time": session.help_req_time,
        "start_time": session.help_ack_time,
        "tutor": session.tutor,
        "end_time": session.help_finish_time,
    })

TRANSITIONS = {
    "NULL": {
        "0": ("SIGNED_IN", on_sign_in),
    },
    "SIGNED_IN": {
        "0": ("NULL", on_sign_out),
        "1": ("HELP_REQ", on_request_help),
    },
    "HELP_REQ": {
        "1": ("SIGNED_IN", on_cancel_help),
        "2": ("HELP_ACK", on_ack_help),
    },
    "HELP_ACK": {
        "2": ("SIGNED_IN", on_finish_help),
    },
}

def step(state, event):
    transition = TRANSITIONS[state].get(event)
    if transition is None:
        return state
    next_state, action = transition
    
    if session.is_time_sync:
        action()
    
    # retry time sync in transitioning to NULL
    elif next_state == "NULL": 
        update_color_and_vibrate("LOADING")
        
        if not session.is_wifi:
            session.connect_wifi(input("[SIMULATION] transitioning to NULL and no time sync nor wifi. should the retry succeed? (y/n) ->").strip().lower() == "y")
        
        if session.is_wifi:
            session.time_sync(input("[SIMULATION] no time sync, should the retry succeed? (y/n) ->").strip().lower() == "y")        
      
    update_color_and_vibrate(next_state)
    return next_state