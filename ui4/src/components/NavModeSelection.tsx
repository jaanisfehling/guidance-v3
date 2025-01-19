import { useContext } from 'react';
import { StateContext } from '../state-provider';

export default function NavModeSelection() {
    const state = useContext(StateContext);

    function handleNavModeChange(event: any) {
        state?.setNavMode(event.target.value);
    }

    return (
        <select
            className="p-2 border rounded bg-sky-100"
            value={state?.navMode || "ahrs"}  // Default to "ahrs" if navMode is not set
            onChange={handleNavModeChange}>
            <option value="ahrs">AHRS Mode (Dead Reckoning)</option>
            <option value="offset_ahrs">AHRS Mode (Offset Dead Reckoning)</option>
            <option value="ins">INS Mode</option>
        </select>
    )
}