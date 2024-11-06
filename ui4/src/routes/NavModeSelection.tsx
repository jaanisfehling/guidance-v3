import { useContext } from 'react';
import { StateContext } from '../state-provider';

export default function NavModeSelection() {
    const state = useContext(StateContext);
    function handleNavModeChange(event: any) {
        const selectedMode = event.target.value;
        state?.setNavMode(selectedMode);
    }
    return (
        <select id="navModeDropdown"
            value={state?.navMode || "ahrs"}  // Default to "ahrs" if navMode is not set
            onChange={handleNavModeChange}>
            <option value="ahrs">AHRS Mode (Dead Reckoning)</option>
            <option value="offset_ahrs">AHRS Mode (Offset Dead Reckoning)</option>
            <option value="ins">INS Mode</option>
        </select>

    );

}