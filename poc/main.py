import session # will be a struct in c++
from fsm import INITIAL_STATE, step

def boot(wifi_connect_on_boot=True, time_sync_on_boot=True):
    ## -- simulation only -- ##
    
    if not wifi_connect_on_boot and time_sync_on_boot:
        print("[SIMULATION] successful time sync without internet is not possible. Going with wifi_connect_on_boot=False, time_sync_on_boot=False")
        time_sync_on_boot = False
    
    ## -- simulation only -- ##

    session.connect_wifi(wifi_connect_on_boot)
    session.time_sync(time_sync_on_boot)
    state = INITIAL_STATE
    while True:
        event = input("->").strip()
        
        # done through polling in actual c++ code
        if event in ["0", "1", "2"]:
            state = step(state, event)
            print(state)

        ## -- simulation only -- ##

        # connect or disconnect wifi
        elif event == "wifi":
            session.connect_wifi(not session.is_wifi)
            
        # unplug
        elif event == "q":
            break
        
        ## -- simulation only -- ##

if __name__ == "__main__":
    boot(wifi_connect_on_boot=True, time_sync_on_boot=True)
