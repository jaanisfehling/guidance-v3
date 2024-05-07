import {createContext, ReactNode, useEffect} from "react";
import useWebSocket from "react-use-websocket";

export type State = {
    lat: number,
    long: number,
    alt: number,
    heading: number,
    roll: number,
    pitch: number,
    speed: number,
}
export type StateContextType = {currentState: State | undefined} | null
 
export const StateContext = createContext<StateContextType>(null);
 
export default function StateProvider({children}: {children?: ReactNode}) {
    const {lastJsonMessage: currentState} = useWebSocket<State>("ws://localhost:9000", {
        shouldReconnect: () => true,
        retryOnError: true
    });

    useEffect(() => {
        console.log(currentState);
    }, [currentState]);

    return (
        <StateContext.Provider value={{currentState}}>
            {children}
        </StateContext.Provider>
    )
}