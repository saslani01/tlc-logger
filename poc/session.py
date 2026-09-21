# shared state
# always `import session` then `session.x`
import time

tutor = None
is_wifi = False
is_time_sync = False
signed_in_time = None
id = None
signed_out_time = None
help_req_time = None
help_cancel_time = None
help_ack_time = None
help_finish_time = None
help_sessions = []


## -- simulation only (passing parameter part) -- ##

def connect_wifi(success, timeout=0):
    time.sleep(timeout)
    global is_wifi
    is_wifi = success
    print(f"[SIMULATION] wifi = {success}")

def time_sync(success, timeout=0):
    time.sleep(timeout)
    global is_time_sync
    is_time_sync = success
    print(f"[SIMULATION] is_time_sync = {success}")

## -- simulation only (passing parameter part) -- ##

