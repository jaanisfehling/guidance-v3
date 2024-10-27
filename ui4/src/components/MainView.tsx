import { useContext, useEffect, useRef } from "react";
import { State, StateContext } from "../state-provider";

const canvas_width = 400;
const canvas_height = 400;
const max_width_in_m = 5;
const max_height_in_m = 5;

function draw(canvas: HTMLCanvasElement, h_dev: number, alt: number, firstState?: State) {
    if (canvas && firstState) {
        canvas.width = canvas_width;
        canvas.height = canvas_height;
        const ctx = canvas.getContext("2d");
        if (ctx) {
            ctx.fillStyle = "#eeeeee";
            ctx.fillRect(0, 0, ctx.canvas.width, ctx.canvas.height);

            ctx.beginPath();
            ctx.moveTo(0, canvas_height / 2);
            ctx.lineTo(canvas_width, canvas_height / 2);
            ctx.stroke();

            ctx.beginPath();
            ctx.moveTo(canvas_width / 2, 0);
            ctx.lineTo(canvas_width / 2, canvas_height);
            ctx.stroke();

            const x = - h_dev * canvas_width / (max_width_in_m * 2) + canvas_width / 2;
            const y = - (alt - firstState.alt) * canvas_height / (max_height_in_m * 2) + canvas_height / 2;
            // console.log("x, y: ", x, y)

            // Circle
            ctx.strokeStyle = "red";
            ctx.beginPath();
            ctx.arc(x, y, 20, 0, 2 * Math.PI);
            ctx.stroke();

            // Crosshair
            ctx.beginPath();
            ctx.moveTo(x, y - 20);
            ctx.lineTo(x, y + 20);
            ctx.moveTo(x - 20, y);
            ctx.lineTo(x + 20, y);
            ctx.stroke();
        }
    }
}

export default function MainView() {
    const state = useContext(StateContext);
    const canvasRef = useRef<HTMLCanvasElement>(null);

    useEffect(() => {
        if (canvasRef.current && state?.currentState) {
            if (state.navMode == "ins") {
                draw(canvasRef.current, state.currentState.ins_h_dev, state.currentState.alt, state.history?.[0]);
            } else if (state.navMode == "ahrs") {
                draw(canvasRef.current, state.currentState.ahrs_h_dev, state.currentState.ahrs_z, state.history?.[0]);
            } else if (state.navMode == "offset_ahrs") {
                draw(canvasRef.current, state.currentState.offset_ahrs_y, state.currentState.offset_ahrs_z, state.history?.[0]);
            }
        }
    }, [state?.currentState]);

    return (
        <div className="h-[400px] w-[400px] border-2 box-content">
            <canvas ref={canvasRef} />
        </div>
    )
}