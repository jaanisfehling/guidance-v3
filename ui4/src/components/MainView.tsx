import { useContext, useEffect, useRef } from "react";
import { StateContext, StateContextType } from "../state-provider";

const canvas_width = 600;
const canvas_height = 600;
const max_width_in_m = 5;
const max_height_in_m = 5;

function draw(canvas: HTMLCanvasElement, state: StateContextType) {
    if (state?.currentState && state?.history?.[0]) {
        canvas.width = canvas_width;
        canvas.height = canvas_height;
        const ctx = canvas.getContext("2d");
        if (ctx) {
            ctx.fillStyle = "#eeeeee";
            ctx.fillRect(0, 0, ctx.canvas.width, ctx.canvas.height);

            //Draw the axes
            ctx.beginPath();
            ctx.moveTo(0, canvas_height / 2);
            ctx.lineTo(canvas_width, canvas_height / 2);
            ctx.stroke();

            ctx.beginPath();
            ctx.moveTo(canvas_width / 2, 0);
            ctx.lineTo(canvas_width / 2, canvas_height);
            ctx.stroke();

            // Set font for tick labels
            ctx.font = "10px Arial";
            ctx.fillStyle = "black";
            for (let i = -max_width_in_m; i <= max_width_in_m; i++) {
                const xPos = (i * canvas_width) / (max_width_in_m * 2) + canvas_width / 2;


                ctx.beginPath();
                ctx.moveTo(xPos, canvas_height / 2);
                ctx.lineTo(xPos, canvas_height / 2);
                ctx.stroke();
                ctx.fillText(i.toString(), xPos - 5, canvas_height / 2 + 15);
            }
            // Add tick marks and labels for y-axis (vertical scale)
            for (let j = -max_height_in_m; j <= max_height_in_m; j++) {
                const yPos = canvas_height / 2 - (j * canvas_height) / (max_height_in_m * 2);

                // Draw tick mark on y-axis
                ctx.beginPath();
                ctx.moveTo(canvas_width / 2 - 5, yPos);
                ctx.lineTo(canvas_width / 2 + 5, yPos);
                ctx.stroke();

                // Draw label for y-axis tick
                ctx.fillText(j.toString(), canvas_width / 2 + 10, yPos + 3);
            }

            let x = 0;
            let y = 0;
            if (state.navMode == "ins") {
                x = - state.currentState.ins_h_dev;
                y = - (state.currentState.alt - state.history[0].alt);
            } else if (state.navMode == "ahrs") {
                x = - state.currentState.ahrs_h_dev;
                y = - state.currentState.ahrs_z;
            } else if (state.navMode == "offset_ahrs") {
                x = - state.currentState.offset_ahrs_y;
                y = - state.currentState.offset_ahrs_z;
            }
            x = - x * canvas_width / (max_width_in_m * 2) + canvas_width / 2;
            y = - y * canvas_height / (max_height_in_m * 2) + canvas_height / 2;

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
        if (canvasRef.current) {
            draw(canvasRef.current, state);
        }
    }, [state?.currentState, state?.navMode]);

    return (
        <div className="h-[600px] w-[600px] border-2 box-content">
            <canvas ref={canvasRef} />
        </div>
    )
}