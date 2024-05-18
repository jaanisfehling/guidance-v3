import { useContext } from "react";
import { StateContext } from "../state-provider";

export default function Setup() {
    const state = useContext(StateContext);

    return (
        <div className="h-full flex items-center justify-center">
            <button onClick={() => state?.sendJsonMessage({action: "set_start"})} className="p-2 border-2 border-gray-400 rounded bg-gray-200 hover:bg-gray-300">Set start</button>
        </div>
    )
}