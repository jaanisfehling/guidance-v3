import { useContext, useEffect, useRef } from "react";
import { StateContext } from "../state-provider";

export default function MainView() {
        const state = useContext(StateContext);
        const canvasRef = useRef<HTMLCanvasElement>(null);

        const canvas_width = 400;
        const canvas_height = 400;
        const max_width_in_m = 5;
        const max_height_in_m = 5;

        useEffect(() => {
            const canvas = canvasRef.current;
            if (canvas) {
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
                }
            }
        }, []);

        useEffect(() => {
            if (state?.currentState) {
                const canvas = canvasRef.current;
                if (canvas) {
                    const ctx = canvas.getContext("2d");
                    if (ctx) {
                        const x = state.currentState.h_dev * canvas_width / (max_width_in_m * 2) + canvas_width / 2;
                        const y = - state.currentState.alt * canvas_height / (max_height_in_m * 2) + canvas_height / 2;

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
        }, [state?.currentState]);
        
        return (
            <div className="h-[400px] w-[400px] border-2 box-content">
                <canvas ref={canvasRef} />
            </div>
        )
}