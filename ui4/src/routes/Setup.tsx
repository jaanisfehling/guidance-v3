import { useContext, useState } from "react";
import { StateContext } from "../state-provider";
import Modal from "react-modal";
import { useNavigate } from "react-router-dom";

const modalStyles = {
    content: {
        top: "50%",
        left: "50%",
        right: "auto",
        bottom: "auto",
        marginRight: "-50%",
        transform: "translate(-50%, -50%)",
    },
};

Modal.setAppElement("#root");

export default function Setup() {
    const state = useContext(StateContext);
    const [resetModalIsOpen, setResetModalIsOpen] = useState(false);
    const [flipSignModalIsOpen, setFlipSignModalIsOpen] = useState(false);
    const [miningModeModalIsOpen, setMiningModalIsOpen] = useState(false);
    const navigate = useNavigate();

    function handleSetOdometerSubmit(e: any) {
        e.preventDefault();
        state?.sendJsonMessage({
            action: "set_odometer",
            auth_token: state?.authToken,
            diameter_in_mm: parseFloat(e.target.diameter_in_mm.value),
            pulses_per_revolution: parseInt(e.target.pulses_per_revolution.value)
        });
        console.log("Set Odometer Prameters", e.target.diameter_in_mm.value, e.target.pulses_per_revolution.value);
    }

    function handlePasswordSubmit(e: any) {
        e.preventDefault();
        state?.login(e.target.password.value);
    }

    function handlePositionCorrectionSubmit(e: any) {
        e.preventDefault();
        state?.sendJsonMessage({
            action: "correct_ahrs_position",
            auth_token: state?.authToken,
            x_diff: parseFloat(e.target.x_diff.value),
            y_diff: parseFloat(e.target.y_diff.value),
            z_diff: parseFloat(e.target.z_diff.value)
        });
        console.log("AHRS Position correction: ", e.target.x_diff.value, e.target.y_diff.value, e.target.z_diff.value);
    }

    return (
        <div className="h-full grid grid-cols-3 gap-4 p-6 items-center justify-center">
            {!state?.authToken && <Modal
                isOpen={!state?.authToken}
                onRequestClose={() => navigate("/")}
                style={modalStyles}
            >
                <div className="flex flex-col space-y-4">
                    <div className="flex justify-between">
                        <h2 className="font-semibold">Enter password</h2>
                        <button onClick={() => navigate("/")} className="">✖</button>
                    </div>
                    <form onSubmit={handlePasswordSubmit} className="flex flex-col space-y-2">
                        <input className="h-10 border-2 p-0.5 rounded-sm" id="password" type="password" placeholder="Password" required />
                        <button className="m-auto p-2 border-2 border-gray-400 rounded bg-gray-200 hover:bg-gray-300">Submit</button>
                    </form>
                </div>
            </Modal>}
            <div className="flex flex-col items-center justify-center space-y-10">
                <button onClick={() => setResetModalIsOpen(true)} className="p-2 border-2 border-black rounded bg-red-500 hover:bg-red-600">Reset navigation</button>
                <Modal
                    isOpen={resetModalIsOpen}
                    onRequestClose={() => setResetModalIsOpen(false)}
                    style={modalStyles}
                >
                    <div className="flex flex-col space-y-4">
                        <div className="flex justify-between">
                            <h2 className="font-semibold">Reset navigation</h2>
                            <button onClick={() => setResetModalIsOpen(false)} className="">✖</button>
                        </div>
                        <p>Are you sure you want to reset navigation? This will delete all current navigation data and set the starting position to the current position.</p>
                        <button onClick={() => {
                            state?.sendJsonMessage({ action: "reset", auth_token: state?.authToken });
                            setResetModalIsOpen(false);
                            console.log("Navigation state has been reset.")
                        }} className="m-auto p-2 border-2 border-black rounded bg-red-500 hover:bg-red-600">Reset navigation</button>
                    </div>
                </Modal>
            </div>
            <div className="flex flex-col items-center justify-center space-y-10">
                <form onSubmit={handleSetOdometerSubmit} className="flex flex-col space-y-2">
                    <input className="h-10 border-2 p-0.5 rounded-sm" id="diameter_in_mm" type="number" placeholder="Diameter in mm" step="0.01" required />
                    <input className="h-10 border-2 p-0.5 rounded-sm" id="pulses_per_revolution" type="number" placeholder="Pulses per revolution" step="1" required />
                    <button className="m-auto p-2 border-2 border-gray-400 rounded bg-gray-200 hover:bg-gray-300">Set Odometer</button>
                </form>
                <button onClick={() => setFlipSignModalIsOpen(true)} className="p-2 border-2 border-black rounded bg-sky-200 hover:bg-sky-300">Reverse Odometer Sign</button>
                <Modal
                    isOpen={flipSignModalIsOpen}
                    onRequestClose={() => setFlipSignModalIsOpen(false)}
                    style={modalStyles}
                >
                    <div className="flex flex-col space-y-4">
                        <div className="flex justify-between">
                            <h2 className="font-semibold">Reverse Odometer Sign</h2>
                            <button onClick={() => setFlipSignModalIsOpen(false)} className="">✖</button>
                        </div>
                        <p>Are you sure you want to reverse the Odometer sign?</p>
                        <button onClick={() => {
                            state?.sendJsonMessage({ action: "flip_odometer_sign", auth_token: state?.authToken });
                            setFlipSignModalIsOpen(false);
                            console.log("Odometer sign has been flipped.");
                        }} className="m-auto p-2 border-2 border-black rounded bg-sky-200 hover:bg-sky-300">Reverse Odometer Sign</button>
                    </div>
                </Modal>
            </div>
            <div className="flex flex-col items-center justify-center space-y-10">
                <div className="flex flex-col items-center justify-center space-y-2">
                    <p className={state?.mining ? "text-green-500" : "text-red-500"}>Mining mode is {state?.mining ? "On" : "Off"}</p>
                    <button onClick={() => setMiningModalIsOpen(true)} className="p-2 border-2 border-black rounded bg-sky-200 hover:bg-sky-300">Mining Mode</button>
                    <small>This is only relevant for TBC telemetry</small>
                </div>
                <Modal
                    isOpen={miningModeModalIsOpen}
                    onRequestClose={() => setMiningModalIsOpen(false)}
                    style={modalStyles}
                >
                    <div className="flex flex-col space-y-4 min-w-80">
                        <div className="flex justify-between">
                            <h2 className="font-semibold">Mining Mode</h2>
                            <button onClick={() => setMiningModalIsOpen(false)} className="">✖</button>
                        </div>
                        <p>Set mining mode:</p>
                        <div className="flex items-center justify-center">
                            <button onClick={() => {
                                state?.sendJsonMessage({ action: "set_mining", auth_token: state?.authToken, mining: true });
                                setMiningModalIsOpen(false);
                                console.log("Entered mining mode.");
                            }} className="m-auto p-2 border-2 border-black rounded bg-sky-200 hover:bg-sky-300">True</button>
                            <button onClick={() => {
                                state?.sendJsonMessage({ action: "set_mining", auth_token: state?.authToken, mining: false });
                                setMiningModalIsOpen(false);
                                console.log("Exited mining mode.");
                            }} className="m-auto p-2 border-2 border-black rounded bg-red-300 hover:bg-red-400">False</button>
                        </div>
                    </div>
                </Modal>
            </div>
            <div className="flex flex-col items-center justify-center space-y-5">
                <h2 className="font-semibold">Position Correction</h2>
                <p>Correct the AHRS position by entering x, y and z deltas. Only affects Offset Dead Reckoning mode.</p>
                <form onSubmit={handlePositionCorrectionSubmit} className="flex flex-col space-y-2">
                    <input className="h-10 border-2 p-0.5 rounded-sm" id="x_diff" type="number" placeholder="X difference in m" step="0.001" required />
                    <input className="h-10 border-2 p-0.5 rounded-sm" id="y_diff" type="number" placeholder="Y difference in m" step="0.001" required />
                    <input className="h-10 border-2 p-0.5 rounded-sm" id="z_diff" type="number" placeholder="Z difference in m" step="0.001" required />
                    <button className="m-auto p-2 border-2 border-gray-400 rounded bg-gray-200 hover:bg-gray-300">Correct Position</button>
                </form>
            </div>
        </div>
    )
}