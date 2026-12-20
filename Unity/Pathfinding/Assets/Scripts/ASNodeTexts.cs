using TMPro;
using UnityEngine;

public class ASNodeTexts : MonoBehaviour
{
    [SerializeField] TMP_Text fCostText;
    [SerializeField] TMP_Text gCostText;
    [SerializeField] TMP_Text hCostText;

    public void UpdateTexts(int g, int h)
    {
        hCostText.text = h.ToString();

        if (g == int.MaxValue)   // Not reached yet
        {
            gCostText.text = "00";
            fCostText.text = "00";
        }
        else
        {
            gCostText.text = g.ToString();
            fCostText.text = g == 0 ? "00" : (g + h).ToString();   // Starting tile special case: Shows fCost as "00" for better readability
        }
    }
}
