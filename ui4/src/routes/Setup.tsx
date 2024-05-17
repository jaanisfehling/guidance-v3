import { useContext } from "react";
import { StateContext } from "../state-provider";

export default function Setup() {
    const state = useContext(StateContext);

    return (
        <div className="h-full">
            <button onClick={() => state?.sendMessage()}>Set start</button>
        </div>
    )
}