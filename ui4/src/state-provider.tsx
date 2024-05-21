import {createContext, ReactNode, useEffect, useState} from "react";
import useWebSocket from "react-use-websocket";

export type State = {
    lat: number,
    long: number,
    alt: number,
    heading: number,
    roll: number,
    pitch: number,
    speed: number,
    distance: number,
    distance_remaining: number,
    h_dev: number,
}

export type StateContextType = {currentState: State | undefined, history: State[], sendJsonMessage: (m: object) => void, readyState: number} | null
 
export const StateContext = createContext<StateContextType>(null);
 
export default function StateProvider({children}: {children?: ReactNode}) {
    const {lastJsonMessage, sendJsonMessage, readyState} = useWebSocket<State>("ws://localhost:9000", {
        shouldReconnect: () => true,
        retryOnError: true
    });
    const [currentState, setCurrentState] = useState<State>(); 
    const [history, setHistory] = useState<State[]>([]);

    useEffect(() => {
        if (lastJsonMessage) {
            setCurrentState(lastJsonMessage);
            setHistory(prev => [...prev, lastJsonMessage]);
        }
    }, [lastJsonMessage]);

    return (
        <StateContext.Provider value={{currentState, history, sendJsonMessage, readyState}}>
            {children}
        </StateContext.Provider>
    )
}