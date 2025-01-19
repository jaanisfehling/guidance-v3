import { useContext, useState } from "react";
import { StateContext } from "../state-provider";
import Modal from "react-modal";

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

    function handleSetTargetSubmit(e: any) {
        e.preventDefault();
        state?.sendJsonMessage({
            action: "set_target",
            distance: parseInt(e.target.distance.value),
            azimuth: parseInt(e.target.azimuth.value),
            depth: parseInt(e.target.depth.value)
        });
        console.log("Set target", e.target.distance.value, e.target.azimuth.value, e.target.depth.value);
    }

    function handleSetOdometerSubmit(e: any) {
        e.preventDefault();
        state?.sendJsonMessage({
            action: "set_odometer",
            diameter_in_mm: parseInt(e.target.diameter_in_mm.value),
            pulses_per_revolution: parseInt(e.target.pulses_per_revolution.value)
        });
        console.log("Set Odometer Prameters", e.target.diameter_in_mm.value, e.target.pulses_per_revolution.value);
    }

    return (
        <div className="h-full grid grid-cols-3 gap-4 p-6 items-center justify-center">
            <div className="flex flex-col items-center justify-center space-y-10">
                <form onSubmit={handleSetTargetSubmit} className="flex flex-col space-y-2">
                    <input className="h-10 border-2 p-0.5 rounded-sm" id="distance" type="number" placeholder="Distance in m" required />
                    <input className="h-10 border-2 p-0.5 rounded-sm" id="azimuth" type="number" placeholder="Azimuth in °" required />
                    <input className="h-10 border-2 p-0.5 rounded-sm" id="depth" type="number" placeholder="Relative depth in m" required />
                    <button className="m-auto p-2 border-2 border-gray-400 rounded bg-gray-200 hover:bg-gray-300">Set Target</button>
                </form>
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
                            state?.sendJsonMessage({ action: "reset" });
                            setResetModalIsOpen(false);
                            console.log("Navigation state has been reset.")
                        }} className="m-auto p-2 border-2 border-black rounded bg-red-500 hover:bg-red-600">Reset navigation</button>
                    </div>
                </Modal>
            </div>
            <div className="flex flex-col items-center justify-center space-y-8">
                <form onSubmit={handleSetOdometerSubmit} className="flex flex-col space-y-2">
                    <input className="h-10 border-2 p-0.5 rounded-sm" id="diameter_in_mm" type="number" placeholder="Diameter in mm" required />
                    <input className="h-10 border-2 p-0.5 rounded-sm" id="pulses_per_revolution" type="number" placeholder="Pulses per revolution" required />
                    <button className="m-auto p-2 border-2 border-gray-400 rounded bg-gray-200 hover:bg-gray-300">Set Odometer</button>
                </form>
                <button onClick={() => setFlipSignModalIsOpen(true)} className="p-2 border-2 border-black rounded bg-sky-200 hover:bg-sky-300">Reverse Odometer's Sign</button>
                <Modal
                    isOpen={flipSignModalIsOpen}
                    onRequestClose={() => setFlipSignModalIsOpen(false)}
                    style={modalStyles}
                >
                    <div className="flex flex-col space-y-4">
                        <div className="flex justify-between">
                            <h2 className="font-semibold">Flip Odometer Sign</h2>
                            <button onClick={() => setFlipSignModalIsOpen(false)} className="">✖</button>
                        </div>
                        <p>Are you sure you want to flip the Odometer sign?</p>
                        <button onClick={() => {
                            state?.sendJsonMessage({ action: "flip_odometer_sign" });
                            setFlipSignModalIsOpen(false);
                            console.log("Odometer sign has been flipped.");
                        }} className="m-auto p-2 border-2 border-black rounded bg-sky-200 hover:bg-sky-300">Reset navigation</button>
                    </div>
                </Modal>
            </div>
        </div>
    )
}